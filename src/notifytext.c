/**
 * @file notifytext.c
 * @brief Portable part of the notifications: whether a run is reported,
 *        the commands for Herald and the script for a Pixoo display.
 *
 * Herald reads its commands with ReadArgs() templates: a value with
 * blanks stands in quotes, in which '*' escapes a quote and itself; TEXT
 * takes the rest of the line as it is and goes last. The Shell wants the
 * same quotes, so the script for PixooCtl uses the same functions.
 */
#include "notifytext.h"
#include "appprefs.h"

#include <stdio.h>
#include <string.h>

int notifytext_wanted(int when, long minimum, int failed, long seconds)
{
    if (when == NOTIFY_NEVER || (when == NOTIFY_ERRORS && !failed)) return 0;
    return seconds >= minimum;
}

/** A command being put together. */
typedef struct Command {
    char *out;      /**< the buffer */
    size_t size;    /**< its size */
    size_t used;    /**< characters in it */
    int full;       /**< something did not fit */
} Command;

/**
 * @brief Append a character.
 * @param c The command.
 * @param ch The character.
 */
static void put(Command *c, char ch)
{
    if (c->used + 1 >= c->size) {
        c->full = 1;
        return;
    }
    c->out[c->used++] = ch;
    c->out[c->used] = '\0';
}

/**
 * @brief Append a text as it is.
 * @param c The command.
 * @param text The text.
 */
static void put_text(Command *c, const char *text)
{
    while (*text != '\0') put(c, *text++);
}

/**
 * @brief Append a keyword with its value in quotes.
 * @param c The command.
 * @param key The keyword with a blank before and "=" after it.
 * @param value The value; line feeds become blanks.
 */
static void put_value(Command *c, const char *key, const char *value)
{
    put_text(c, key);
    put(c, '"');
    for (; *value != '\0'; ++value) {
        if (*value == '"' || *value == '*') put(c, '*');
        put(c, *value == '\n' || *value == '\r' ? ' ' : *value);
    }
    put(c, '"');
}

/**
 * @brief Begin a command.
 * @param[out] c The command.
 * @param out The buffer.
 * @param size Its size (at least 1).
 * @param name The command's name.
 */
static void begin(Command *c, char *out, size_t size, const char *name)
{
    c->out = out;
    c->size = size;
    c->used = 0;
    c->full = 0;
    out[0] = '\0';
    put_text(c, name);
}

int notifytext_herald_register(char *out, size_t size, const char *app, const char *icon)
{
    Command c;
    begin(&c, out, size, "REGISTERAPP");
    put_value(&c, " APP=", app);
    if (icon[0] != '\0') put_value(&c, " ICON=", icon);
    return !c.full;
}

int notifytext_herald_notify(char *out, size_t size, const char *app, const char *port, const char *back,
                             int failed, const char *title, const char *text)
{
    Command c;
    begin(&c, out, size, "NOTIFY");
    put_value(&c, " APP=", app);
    put_text(&c, failed ? " PRI=5" : " PRI=3");
    put_value(&c, " TITLE=", title);
    if (port[0] != '\0') {
        put_value(&c, " BACKRXMSG=", back);
        put_value(&c, " AREXXPORT=", port);
    }
    put_text(&c, " TEXT=");
    for (; *text != '\0'; ++text) {
        if (*text == '\n') put_text(&c, "\\n");
        else put(&c, *text);
    }
    return !c.full;
}

/* -- Pixoo ------------------------------------------------------------------ */

/** Width of the display in pixels. */
#define PIXOO_SIZE 64
/** Top row of the text, below the symbol of the pictures. */
#define PIXOO_TEXT_Y 52

/**
 * @brief Advance of a character in pixoo.library's font (pixoo_font.c
 *        there): its width and one pixel.
 * @param c The character.
 * @return The advance in pixels.
 */
static int pixoo_advance(char c)
{
    if (c == '\0') return 0;
    if (strchr("!'.:i|", c) != NULL) return 2;
    if (strchr(" (),;[]`jlr", c) != NULL) return 3;
    if (strchr("#N~", c) != NULL) return 5;
    if (strchr("MWmw", c) != NULL) return 6;
    return 4;
}

int notifytext_pixoo_width(const char *text, size_t length)
{
    int w = 0;
    size_t i;
    for (i = 0; i < length; ++i) w += pixoo_advance(text[i]);
    return w > 0 ? w - 1 : 0;
}

/**
 * @brief Append a number.
 * @param c The command.
 * @param n The number.
 */
static void put_number(Command *c, long n)
{
    char text[24];
    snprintf(text, sizeof(text), "%ld", n);
    put_text(c, text);
}

/**
 * @brief Append PixooCtl and the display's address.
 * @param c The script.
 * @param m The message.
 * @param out The file for the output, or NULL.
 */
static void put_pixooctl(Command *c, const PixooMessage *m, const char *out)
{
    /* a plain name is looked for in the command path, like any command */
    if (strpbrk(m->command, " \"*;") == NULL) put_text(c, m->command);
    else put_value(c, "", m->command);
    if (out != NULL) put_value(c, " >", out);
    put_value(c, " HOST=", m->host);
}

/**
 * @brief Append the line that selects a channel.
 * @param c The script.
 * @param m The message.
 * @param channel The channel (0 to 3).
 */
static void put_channel(Command *c, const PixooMessage *m, long channel)
{
    put_pixooctl(c, m, NULL);
    put_text(c, " CHANNEL=");
    put_number(c, channel);
    put(c, '\n');
}

int notifytext_pixoo_script(char *out, size_t size, const PixooMessage *m)
{
    Command c;
    char text[40], colour[8];
    size_t n = 0, i;
    long k;

    while (m->text[n] != '\0' && n < sizeof(text) - 1 && notifytext_pixoo_width(m->text, n + 1) <= PIXOO_SIZE - 2) ++n;
    /* the Shell runs what stands between backticks, in quotes too */
    for (i = 0; i < n; ++i) text[i] = m->text[i] == '`' ? '\'' : m->text[i];
    text[n] = '\0';
    snprintf(colour, sizeof(colour), "%06lX", m->colour & 0xFFFFFFUL);

    begin(&c, out, size, "FailAt 21\n");
    if (m->after == PIXOO_PREVIOUS) {
        put_value(&c, "If NOT EXISTS ", m->channel);
        put(&c, '\n');
        put_pixooctl(&c, m, m->channel);
        put_text(&c, " CMD={\"Command\":\"Channel/GetIndex\"}\nIf WARN\nSkip end\nEndIf\nEndIf\n");
        put_value(&c, "If NOT EXISTS ", m->marker);
        put_text(&c, "\nQuit\nEndIf\n");
    }
    put_pixooctl(&c, m, NULL);
    put_text(&c, " FILL=000000");
    put_value(&c, " IMAGE=", m->image);
    if (n > 0) {
        put_value(&c, " TEXT=", text);
        put_text(&c, " X=");
        put_number(&c, (PIXOO_SIZE - notifytext_pixoo_width(text, n)) / 2);
        put_text(&c, " Y=");
        put_number(&c, PIXOO_TEXT_Y);
        put_text(&c, " COLOR=");
        put_text(&c, colour);
    }
    put(&c, '\n');
    if (m->after != PIXOO_STAY) {
        put_text(&c, "If WARN\nSkip end\nEndIf\nWait ");
        put_number(&c, m->seconds);
        put_value(&c, "\nIf NOT EXISTS ", m->marker);
        put_text(&c, "\nQuit\nEndIf\n");
        if (m->after == PIXOO_PREVIOUS) {
            /* the answer: {"error_code": 0, "SelectIndex":2} */
            for (k = 1; k <= 3; ++k) {
                put_value(&c, "Search >NIL: ", m->channel);
                put_text(&c, " SEARCH=\"SelectIndex*\":");
                put_number(&c, k);
                put_text(&c, "\" QUIET\nIf NOT WARN\n");
                put_channel(&c, m, k);
                put_text(&c, "Skip end\nEndIf\n");
            }
            put_channel(&c, m, 0);      /* 0, or an unknown one */
        } else {
            put_channel(&c, m, m->after - PIXOO_CLOCK);
        }
    }
    put_text(&c, "Lab end\n");
    /* only its own files: without the marker they belong to a newer one */
    put_value(&c, "If EXISTS ", m->marker);
    put_value(&c, "\nDelete >NIL: ", m->marker);
    put_value(&c, " ", m->channel);
    put_text(&c, " QUIET\nEndIf\n");
    return !c.full;
}

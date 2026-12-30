/**
 * @file notifytext.c
 * @brief Portable part of the notifications: whether a run is reported,
 *        and the commands for Herald.
 *
 * Herald reads its commands with ReadArgs() templates: a value with
 * blanks stands in quotes, in which '*' escapes a quote and itself; TEXT
 * takes the rest of the line as it is and goes last.
 */
#include "notifytext.h"
#include "appprefs.h"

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

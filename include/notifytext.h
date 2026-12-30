/**
 * @file notifytext.h
 * @brief Portable part of the notifications: whether a run is reported,
 *        the commands for Herald and the script for a Pixoo display (no
 *        Amiga headers).
 */
#ifndef NOTIFYTEXT_H
#define NOTIFYTEXT_H

#include <stddef.h>

/**
 * @brief Tell whether the end of a run is reported.
 * @param when The setting (NotifyWhen in appprefs.h).
 * @param minimum The shortest run reported, in seconds.
 * @param failed Non-zero if the run failed.
 * @param seconds How long it took.
 * @return Non-zero if it is.
 */
int notifytext_wanted(int when, long minimum, int failed, long seconds);

/**
 * @brief Make the command that makes TinyDev known to Herald
 *        (REGISTERAPP).
 * @param[out] out The command.
 * @param size Its size.
 * @param app The program's name.
 * @param icon Its icon without ".info", "" for none.
 * @return Non-zero on success, 0 if it does not fit.
 */
int notifytext_herald_register(char *out, size_t size, const char *app, const char *icon);

/**
 * @brief Make Herald's NOTIFY for the end of a run.
 *
 * Line feeds in the texts become Herald's "\\n" (a line break in the text,
 * a blank in the title).
 *
 * @param[out] out The command.
 * @param size Its size.
 * @param app The program's name, as registered.
 * @param port The ARexx port a double-click on the message goes to, ""
 *        for none.
 * @param back The command sent to it.
 * @param failed Non-zero for a run that failed (a higher priority).
 * @param title The first line.
 * @param text The text below it.
 * @return Non-zero on success, 0 if it does not fit.
 */
int notifytext_herald_notify(char *out, size_t size, const char *app, const char *port, const char *back,
                             int failed, const char *title, const char *text);

/** What the script for a Pixoo needs to know. */
typedef struct PixooMessage {
    const char *command;    /**< PixooCtl, a name in the command path or a path */
    const char *host;       /**< the display's address */
    const char *image;      /**< the picture (64 x 64) */
    const char *text;       /**< the text below its symbol, cut to the display's width */
    unsigned long colour;   /**< its colour (0xRRGGBB) */
    long seconds;           /**< how long the message stays */
    int after;              /**< PixooAfter: what is shown then */
    const char *marker;     /**< a file that is there while this message is the latest */
    const char *channel;    /**< the file for the display's answer about its channel */
} PixooMessage;

/**
 * @brief Width of a text in the font built into pixoo.library.
 * @param text The text.
 * @param length Its length.
 * @return The width in pixels, without the space after the last character.
 */
int notifytext_pixoo_width(const char *text, size_t length);

/**
 * @brief Write the AmigaDOS script that shows a message on a Pixoo and
 *        brings the channel back.
 *
 * It asks for the channel first (only for #PIXOO_PREVIOUS, and only if
 * the file of the answer is not there from a message this one replaces),
 * draws, waits and selects the channel. When the marker is gone, a newer
 * message has taken over: the script ends and leaves the channel to that
 * one's script. If the display does not answer, it ends at once.
 *
 * @param[out] out The script.
 * @param size Its size.
 * @param m The message.
 * @return Non-zero on success, 0 if it does not fit.
 */
int notifytext_pixoo_script(char *out, size_t size, const PixooMessage *m);

#endif

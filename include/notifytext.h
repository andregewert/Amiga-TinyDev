/**
 * @file notifytext.h
 * @brief Portable part of the notifications: whether a run is reported,
 *        and the commands for Herald (no Amiga headers).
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

#endif

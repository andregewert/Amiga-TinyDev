/**
 * @file notify.c
 * @brief Notifications: the end of Build and of git's Fetch, Pull, Push
 *        and Clone, reported while the user works in another program.
 *
 * notify_job_done() is called by build.c for every run. Nothing is sent
 * while a window of TinyDev is active (the output window's status line
 * tells it), for a run the user stopped, or if the settings do not want it
 * (notifytext_wanted()).
 *
 * Herald is a notification server with an ARexx port, HERALD; without it
 * nothing happens. The messages go to it without RexxMast and are not
 * waited for: the answers come to a port of ours and are only freed. The
 * same port is public, so a double-click on the message can send its
 * command back (#BACK_COMMAND), which brings TinyDev to the front. Herald
 * keeps a name registered and answers a second REGISTERAPP with an error
 * that means nothing, so it goes ahead of every message (Herald may have
 * been restarted). TinyDev does not unregister when it quits: that would
 * close messages still shown.
 *
 * CreateRexxMsg() leaves the node's name NULL without a name of a host;
 * Herald takes only messages named "REXX" for ARexx messages.
 *
 * A Pixoo display (Divoom, 64 x 64 pixels) shows a picture for the result
 * with the project's name through PixooCtl, the Shell command of PixooLib.
 * A script does it (notifytext_pixoo_script()), started asynchronously, so
 * a display that does not answer holds up nothing; it also waits and
 * brings the channel back, after TinyDev has quit too. Every message has a
 * marker file: a new message deletes the one of the last, whose script
 * then ends without touching the display, and takes over the file with the
 * channel shown before. The scripts are deleted with the next message or
 * when TinyDev quits; one still running stays (the Shell has it open).
 *
 * RexxSysBase is the one of scoutlink.c, whose cleanup closes it.
 */
#include "editor.h"
#include "notifytext.h"

#include <dos/dostags.h>
#include <exec/memory.h>
#include <intuition/intuitionbase.h>
#include <proto/dos.h>
#include <proto/exec.h>
#include <proto/intuition.h>
#include <proto/rexxsyslib.h>
#include <rexx/errors.h>
#include <rexx/rxslib.h>
#include <rexx/storage.h>

#include <stdio.h>
#include <string.h>

extern struct RxsLib *RexxSysBase;      /* scoutlink.c */

/** Herald's ARexx port. */
#define HERALD_PORT "HERALD"
/** The command Herald sends back after a double-click. */
#define BACK_COMMAND "SHOW"

/** State of the notifications. */
static struct {
    struct MsgPort *port;               /* public: answers and commands from Herald */
    char name[32];                      /* its name */
    long waiting;                       /* messages not answered yet */
} nt;

/** Scripts for the Pixoo remembered to be deleted. */
#define PIXOO_SCRIPTS 8

/** State of the messages on the Pixoo. */
static struct {
    char marker[EDITOR_PATH_MAX];       /* the marker of the last message, "" before the first */
    char channel[EDITOR_PATH_MAX];      /* its file for the channel shown before */
    char scripts[PIXOO_SCRIPTS][EDITOR_PATH_MAX]; /* scripts not deleted yet, "" for none */
} px;

/**
 * @brief Tell whether a window of TinyDev is the active one.
 * @return Non-zero if it is.
 */
static int is_active(void)
{
    ULONG lock = LockIBase(0);
    struct Window *w = IntuitionBase->ActiveWindow;
    int ours = w != NULL && w->UserPort != NULL && w->UserPort->mp_SigTask == FindTask(NULL);
    UnlockIBase(lock);
    return ours;
}

/**
 * @brief Make the public port, once, with a number if another TinyDev has
 *        the name.
 * @return Non-zero if it is there.
 */
static int open_port(void)
{
    struct MsgPort *p;
    int n;
    if (nt.port != NULL) return 1;
    if ((p = CreateMsgPort()) == NULL) return 0;
    for (n = 1; n < 100 && nt.port == NULL; ++n) {
        snprintf(nt.name, sizeof(nt.name), "TINYDEV.%d", n);
        Forbid();
        if (FindPort((STRPTR)nt.name) == NULL) {
            p->mp_Node.ln_Name = nt.name;
            p->mp_Node.ln_Pri = 0;
            AddPort(p);
            nt.port = p;
        }
        Permit();
    }
    if (nt.port == NULL) DeleteMsgPort(p);
    return nt.port != NULL;
}

/**
 * @brief Free an answered message of ours.
 * @param rx The message.
 */
static void free_message(struct RexxMsg *rx)
{
    DeleteArgstring((UBYTE *)rx->rm_Args[0]);
    DeleteRexxMsg(rx);
}

/**
 * @brief Send Herald a command; its answer is not looked at.
 * @param command The command.
 * @return Non-zero if it was sent (Herald runs).
 */
static int herald_send(const char *command)
{
    struct MsgPort *herald;
    struct RexxMsg *rx = CreateRexxMsg(nt.port, NULL, NULL);
    if (rx == NULL) return 0;
    rx->rm_Node.mn_Node.ln_Name = (char *)"REXX";
    rx->rm_Args[0] = (STRPTR)CreateArgstring((STRPTR)command, (ULONG)strlen(command));
    if (rx->rm_Args[0] == NULL) {
        DeleteRexxMsg(rx);
        return 0;
    }
    rx->rm_Action = RXCOMM;             /* no result string wanted */
    Forbid();
    if ((herald = FindPort((STRPTR)HERALD_PORT)) != NULL) PutMsg(herald, (struct Message *)rx);
    Permit();
    if (herald == NULL) {
        free_message(rx);
        return 0;
    }
    ++nt.waiting;
    return 1;
}

/**
 * @brief Report the end of a run with Herald, if it runs.
 * @param app The application state.
 * @param failed Non-zero if the run failed.
 * @param title The message's title.
 * @param text Its text.
 */
static void herald_report(EditorApp *app, int failed, const char *title, const char *text)
{
    static char command[EDITOR_PATH_MAX + 700], icon[EDITOR_PATH_MAX];
    struct MsgPort *herald;
    Forbid();
    herald = FindPort((STRPTR)HERALD_PORT);
    Permit();
    if (herald == NULL) return;
    if (RexxSysBase == NULL &&
        (RexxSysBase = (struct RxsLib *)OpenLibrary((STRPTR)"rexxsyslib.library", 36)) == NULL) return;
    if (!open_port()) return;
    /* Herald does not know our PROGDIR: */
    if (app->settings.icon_name[0] == '\0' ||
        !NameFromLock(GetProgramDir(), (STRPTR)icon, sizeof(icon)) ||
        !AddPart((STRPTR)icon, FilePart((STRPTR)app->settings.icon_name), sizeof(icon)))
        icon[0] = '\0';
    if (!notifytext_herald_register(command, sizeof(command), APP_NAME, icon) || !herald_send(command)) return;
    if (notifytext_herald_notify(command, sizeof(command), APP_NAME, nt.name, BACK_COMMAND, failed, title, text))
        herald_send(command);
}

/**
 * @brief Tell whether a file exists.
 * @param path The file.
 * @return Non-zero if it does.
 */
static int file_exists(const char *path)
{
    BPTR lock = Lock((STRPTR)path, ACCESS_READ);
    if (lock != 0) UnLock(lock);
    return lock != 0;
}

/**
 * @brief Delete the scripts that have ended (one still running cannot be
 *        deleted and stays remembered).
 * @return A free place for another script, the first one if none is free.
 */
static char *delete_scripts(void)
{
    char *place = NULL;
    int i;
    for (i = 0; i < PIXOO_SCRIPTS; ++i) {
        if (px.scripts[i][0] != '\0' &&
            (DeleteFile((STRPTR)px.scripts[i]) || IoErr() == ERROR_OBJECT_NOT_FOUND)) px.scripts[i][0] = '\0';
        if (px.scripts[i][0] == '\0' && place == NULL) place = px.scripts[i];
    }
    return place != NULL ? place : px.scripts[0];
}

/**
 * @brief Write a file.
 * @param path The file.
 * @param text Its contents.
 * @return Non-zero on success.
 */
static int write_file(const char *path, const char *text)
{
    BPTR fh = Open((STRPTR)path, MODE_NEWFILE);
    int ok;
    if (fh == 0) return 0;
    ok = FPuts(fh, (STRPTR)text) == 0;
    ok = Close(fh) && ok;
    if (!ok) DeleteFile((STRPTR)path);
    return ok;
}

/**
 * @brief Run a script in the background, without a window.
 * @param script The script.
 * @return Non-zero if it was started.
 */
static int run_script(const char *script)
{
    char command[EDITOR_PATH_MAX + 16];
    BPTR in = Open((STRPTR)"NIL:", MODE_OLDFILE), out = Open((STRPTR)"NIL:", MODE_NEWFILE), path = 0;
    LONG rc = -1;
    if (in != 0 && out != 0) {
        snprintf(command, sizeof(command), "Execute \"%s\"", script);
        path = cmdpath_copy();
        rc = SystemTags((STRPTR)command, SYS_Input, (ULONG)in, SYS_Output, (ULONG)out,
                        SYS_Asynch, TRUE, SYS_UserShell, TRUE,
                        path != 0 ? NP_Path : TAG_IGNORE, (ULONG)path, TAG_DONE);
    }
    if (rc != -1) return 1;             /* the system closes and frees them */
    if (in != 0) Close(in);
    if (out != 0) Close(out);
    if (path != 0) cmdpath_free(path);
    return 0;
}

/**
 * @brief Report the end of a run on the Pixoo.
 * @param app The application state.
 * @param failed Non-zero if the run failed.
 * @param project The project's name.
 */
static void pixoo_report(EditorApp *app, int failed, const char *project)
{
    static char image[EDITOR_PATH_MAX], text[4 * EDITOR_PATH_MAX + 4000];
    const Settings *s = &app->settings;
    PixooMessage m;
    char *script = delete_scripts();
    int showing;

    if (s->pixoohost[0] == '\0' ||
        !NameFromLock(GetProgramDir(), (STRPTR)image, sizeof(image)) ||
        !AddPart((STRPTR)image, (STRPTR)(failed ? "Images/Pixoo-Failed.iff" : "Images/Pixoo-OK.iff"),
                 sizeof(image))) return;
    /* the last message is still there: its script gives up, and the display
     * goes back to the channel from before it */
    showing = px.marker[0] != '\0' && file_exists(px.marker);
    if (showing) DeleteFile((STRPTR)px.marker);
    if (!temp_name(app, ".marker", px.marker, sizeof(px.marker)) ||
        (!showing && !temp_name(app, ".channel", px.channel, sizeof(px.channel))) ||
        !temp_name(app, ".script", script, EDITOR_PATH_MAX)) {
        px.marker[0] = script[0] = '\0';
        return;
    }
    m.command = s->pixoocommand;
    m.host = s->pixoohost;
    m.image = image;
    m.text = project;
    m.colour = failed ? 0xFF6060 : 0x60FF80;
    m.seconds = s->pixooseconds;
    m.after = s->pixooafter;
    m.marker = px.marker;
    m.channel = px.channel;
    if (notifytext_pixoo_script(text, sizeof(text), &m) && write_file(px.marker, "\n")) {
        if (write_file(script, text) && run_script(script)) return;
        DeleteFile((STRPTR)px.marker);
    }
    DeleteFile((STRPTR)script);
    px.marker[0] = script[0] = '\0';
}

void notify_job_done(EditorApp *app, const char *project, const char *result, int failed, long seconds)
{
    char text[300];
    size_t n;
    if (!notifytext_wanted(app->settings.notify, app->settings.notifysecs, failed, seconds) || is_active())
        return;
    snprintf(text, sizeof(text), "%s\n", result);
    n = strlen(text);
    snprintf(text + n, sizeof(text) - n, S(MSG_NOTIFY_DURATION), seconds / 60, seconds % 60);
    if (project[0] == '\0') project = APP_NAME;
    if (app->settings.herald) herald_report(app, failed, project, text);
    if (app->settings.pixoo) pixoo_report(app, failed, project);
}

ULONG notify_sigmask(void)
{
    return nt.port != NULL ? 1UL << nt.port->mp_SigBit : 0;
}

/**
 * @brief Take the messages at the port: answers are freed, commands
 *        answered.
 * @return Non-zero if Herald asks to show TinyDev.
 */
static int take_messages(void)
{
    struct RexxMsg *rx;
    int show = 0;
    if (nt.port == NULL) return 0;
    while ((rx = (struct RexxMsg *)GetMsg(nt.port)) != NULL) {
        if (rx->rm_Node.mn_Node.ln_Type == NT_REPLYMSG) {
            free_message(rx);
            --nt.waiting;
            continue;
        }
        if (rx->rm_Args[0] != NULL && strcmp((const char *)rx->rm_Args[0], BACK_COMMAND) == 0) {
            show = 1;
            rx->rm_Result1 = RC_OK;
        } else {
            rx->rm_Result1 = RC_ERROR;
        }
        rx->rm_Result2 = 0;
        ReplyMsg((struct Message *)rx);
    }
    return show;
}

void notify_handle(EditorApp *app)
{
    if (take_messages()) ui_to_front(app);
}

void notify_cleanup(void)
{
    int tries;
    delete_scripts();
    if (nt.port == NULL) return;
    RemPort(nt.port);                   /* no new commands */
    /* Herald answers at once; wait for it at most about 4 seconds */
    for (tries = 0; tries < 100; ++tries) {
        take_messages();
        if (nt.waiting <= 0) break;
        Delay(2);
    }
    /* otherwise the port stays: a late answer must not reach freed memory */
    if (nt.waiting <= 0) DeleteMsgPort(nt.port);
    nt.port = NULL;
}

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
 * RexxSysBase is the one of scoutlink.c, whose cleanup closes it.
 */
#include "editor.h"
#include "notifytext.h"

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

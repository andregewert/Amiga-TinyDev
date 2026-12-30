/**
 * @file benchbar_client.c
 * @brief Client side of BenchBar's interface: hides the messages (see benchbar.h).
 *
 * To be compiled along with the program that uses it. Needs only
 * exec.library.
 *
 * Copyright (c) 2026 André Gewert <agewert@ubergeek.de>
 * Released under the MIT License, see LICENSE.
 */
#include <exec/memory.h>

#include <proto/exec.h>

#include "benchbar.h"

/** A symbol of this program. */
struct BarSymbol {
    struct MsgPort *port;       /**< replies to wait */
    struct BarMessage wait;     /**< the message BenchBar keeps until something happens */
    BOOL waiting;               /**< whether BenchBar has it */
    BOOL lost;                  /**< whether there was no BenchBar to take it */
    BOOL gone;                  /**< whether #BAR_EV_GONE was reported */
};

/**
 * @brief Fill in a message and send it.
 * @param m The message, with command and arguments.
 * @param reply The port for the reply.
 * @return FALSE if BenchBar is not running.
 */
static BOOL send(struct BarMessage *m, struct MsgPort *reply)
{
    struct MsgPort *server;

    m->msg.mn_Node.ln_Type = NT_MESSAGE;
    m->msg.mn_ReplyPort = reply;
    m->msg.mn_Length = sizeof *m;
    m->version = BAR_PROTOCOL;
    m->task = FindTask(NULL);
    m->result = BAR_NOTRUNNING;
    Forbid();
    if ((server = FindPort((STRPTR)BAR_PORT))) PutMsg(server, &m->msg);
    Permit();
    return server != NULL;
}

/**
 * @brief Send a message and wait for the answer.
 * @param m The message, with command and arguments.
 * @return enum BarResult.
 */
static LONG exchange(struct BarMessage *m)
{
    struct MsgPort *reply = CreateMsgPort();

    if (!reply) return BAR_NOMEM;
    if (send(m, reply)) {
        WaitPort(reply);
        GetMsg(reply);
    }
    DeleteMsgPort(reply);
    return m->result;
}

/**
 * @brief Give BenchBar the message for the next event.
 * @param symbol The symbol.
 */
static void wait_for_event(struct BarSymbol *symbol)
{
    symbol->wait.command = BAR_CMD_WAIT;
    symbol->waiting = send(&symbol->wait, symbol->port);
    if (symbol->waiting) return;
    /* there will be no reply, so wake up the program ourselves */
    symbol->lost = TRUE;
    Signal(FindTask(NULL), bar_signal(symbol));
}

struct BarSymbol *bar_open(const char *name, const struct TagItem *tags, LONG *result)
{
    struct BarSymbol *symbol = AllocVec(sizeof *symbol, MEMF_PUBLIC | MEMF_CLEAR);
    struct BarMessage m = { 0 };
    LONG r = BAR_NOMEM;

    m.command = BAR_CMD_OPEN;
    m.name = name;
    m.tags = tags;
    if (symbol && (symbol->port = CreateMsgPort())) r = exchange(&m);
    if (result) *result = r;
    if (r == BAR_OK) {
        symbol->wait.symbol = m.symbol;
        wait_for_event(symbol);
        return symbol;
    }
    if (symbol && symbol->port) DeleteMsgPort(symbol->port);
    if (symbol) FreeVec(symbol);
    return NULL;
}

LONG bar_set(struct BarSymbol *symbol, const struct TagItem *tags)
{
    struct BarMessage m = { 0 };

    m.command = BAR_CMD_SET;
    m.symbol = symbol->wait.symbol;
    m.tags = tags;
    return exchange(&m);
}

LONG bar_size(void)
{
    struct BarMessage m = { 0 };

    m.command = BAR_CMD_SIZE;
    return exchange(&m) == BAR_OK ? (LONG)m.event.value : BAR_SYMBOL_SIZE;
}

ULONG bar_signal(const struct BarSymbol *symbol)
{
    return 1UL << symbol->port->mp_SigBit;
}

BOOL bar_event(struct BarSymbol *symbol, struct BarEvent *event)
{
    if (symbol->gone) return FALSE;
    if (symbol->waiting) {
        if (!GetMsg(symbol->port)) return FALSE;
        symbol->waiting = FALSE;
        if (symbol->wait.result == BAR_OK) {
            *event = symbol->wait.event;
            if (event->type == BAR_EV_GONE) symbol->gone = TRUE;
            else wait_for_event(symbol);
            return TRUE;
        }
        /* another BenchBar has been started meanwhile */
        symbol->lost = TRUE;
    }
    if (!symbol->lost) return FALSE;
    symbol->gone = TRUE;
    event->type = BAR_EV_GONE;
    event->value = BAR_GONE_QUIT;
    event->left = event->top = event->width = event->height = 0;
    return TRUE;
}

void bar_close(struct BarSymbol *symbol)
{
    struct BarMessage m = { 0 };
    int replies;

    if (!symbol) return;
    replies = symbol->waiting ? 1 : 0;
    /* both replies go to the same port, so this cannot fail for lack of memory */
    m.command = BAR_CMD_CLOSE;
    m.symbol = symbol->wait.symbol;
    if (!symbol->gone && send(&m, symbol->port)) replies++;
    while (replies > 0) {
        WaitPort(symbol->port);
        while (GetMsg(symbol->port)) replies--;
    }
    DeleteMsgPort(symbol->port);
    FreeVec(symbol);
}

LONG bar_attention(const struct Window *window, BOOL on)
{
    struct BarMessage m = { 0 };

    m.command = BAR_CMD_ATTENTION;
    m.window = window;
    m.on = on;
    return exchange(&m);
}

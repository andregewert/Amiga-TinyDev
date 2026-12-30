/*
 * {$NAME} - {$PURPOSE}
 *
 * Copyright (c) {$YEAR} {$AUTHOR}
 * {$AUTHORMAIL}
 * Created {$DATE}
 *
 * An applet of BenchBar: a lamp beside the clock. A click switches it, the
 * menu has "Quit". The tooltype COLOR (#RRGGBB) of the icon is its colour.
 * Change draw(), the menu and what a click does to make it your own.
 *
 * Made from HelloApplet of BenchBar, Copyright (c) 2026 André Gewert,
 * MIT License, see benchbar.license.
 */
#include <dos/dos.h>
#include <workbench/workbench.h>

#include <proto/dos.h>
#include <proto/exec.h>
#include <proto/icon.h>

#include <stdlib.h>

#include "benchbar.h"

/* The name of the symbol. It has to be that of the program file, with at
 * most 31 characters and without a comma, or BenchBarPrefs cannot offer it. */
#define NAME      "{$NAME}"
#define ITEM_QUIT 1                 /* the item "Quit" of the menu */

/* The stack the C startup code gives the program. */
unsigned long __stack = 16384;

static const char version[] = "$VER: " NAME " 1.0 ({$DATE.amiga})";

struct Library *IconBase = NULL;    /* only open while the tooltypes are read */

static ULONG pixels[BAR_SIZE_MAX * BAR_SIZE_MAX];   /* the picture */
static ULONG colour = 0xFFFFD040;                   /* colour of the lamp */

/* Read the tooltypes. BenchBar starts applets like from the Shell, so there
 * is no WBStartup. */
static void read_tooltypes(void)
{
    char name[64];
    struct DiskObject *icon;
    const char *value;
    BPTR old;

    if (!GetProgramName((STRPTR)name, sizeof name)) return;
    if (!(IconBase = OpenLibrary((STRPTR)"icon.library", 36))) return;
    old = CurrentDir(GetProgramDir());
    if ((icon = GetDiskObject(FilePart((STRPTR)name)))) {
        value = (const char *)FindToolType((APTR)icon->do_ToolTypes, (STRPTR)"COLOR");
        if (value && *value == '#') colour = 0xFF000000 | strtoul(value + 1, NULL, 16);
        FreeDiskObject(icon);
    }
    CurrentDir(old);
    CloseLibrary(IconBase);
}

/* Draw the lamp, size pixels wide and high, on or off. */
static void draw(int size, BOOL on)
{
    int x, y;

    for (y = 0; y < size; y++) {
        for (x = 0; x < size; x++) {
            int dx = 2 * x - size + 1, dy = 2 * y - size + 1, d = dx * dx + dy * dy;

            pixels[y * size + x] = d < size * size / 2 ? (on ? colour : 0xFF606060) :
                                   d < size * size * 3 / 4 ? 0xFF202020 : 0;
        }
    }
}

/* Show the symbol until something ends it; returns TRUE if BenchBar has
 * ended or is not running: try again later. */
static BOOL run(void)
{
    static const struct BarMenuItem menu[] = { { ITEM_QUIT, "Quit", 0 }, { 0, NULL, 0 } };
    struct TagItem tags[] = {
        { BAR_Size, bar_size() },           /* first, it is changed below */
        { BAR_Pixels, (ULONG)pixels },
        { BAR_Hint, (ULONG)"Off" },
        { BAR_Menu, (ULONG)menu },
        { TAG_DONE, 0 }
    };
    BOOL on = FALSE, done = FALSE, again = FALSE;
    struct BarSymbol *symbol;
    struct BarEvent event;
    LONG result;

    draw(tags[0].ti_Data, on);
    if (!(symbol = bar_open(NAME, tags, &result))) return result == BAR_NOTRUNNING;
    while (!done) {
        if (Wait(bar_signal(symbol) | SIGBREAKF_CTRL_C) & SIGBREAKF_CTRL_C) done = TRUE;
        while (bar_event(symbol, &event)) {
            switch (event.type) {
            case BAR_EV_CLICK:              /* here your applet does its work */
                on = !on;
                break;
            case BAR_EV_SIZE:               /* another theme */
                tags[0].ti_Data = event.value;
                break;
            case BAR_EV_MENU:
                if (event.value == ITEM_QUIT) done = TRUE;
                break;
            case BAR_EV_GONE:
                again = event.value == BAR_GONE_QUIT;
                done = TRUE;
                break;
            }
        }
        if (!done) {
            draw(tags[0].ti_Data, on);
            tags[2].ti_Data = (ULONG)(on ? "On" : "Off");
            bar_set(symbol, tags);
        }
    }
    bar_close(symbol);
    return again;
}

int main(void)
{
    int i;

    (void)version;
    read_tooltypes();
    /* started before BenchBar, or BenchBar was ended: look for it every five seconds */
    while (run()) {
        for (i = 0; i < 50; i++) {
            Delay(TICKS_PER_SECOND / 10);
            if (CheckSignal(SIGBREAKF_CTRL_C)) return RETURN_OK;
        }
    }
    return RETURN_OK;
}

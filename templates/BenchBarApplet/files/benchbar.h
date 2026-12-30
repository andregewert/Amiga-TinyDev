/**
 * @file benchbar.h
 * @brief Interface of BenchBar for other programs: symbols beside the clock,
 *        windows that need attention.
 *
 * A program compiles benchbar_client.c along and calls its functions. They
 * hide the messages that are described further below. With bebbo's gcc, for
 * example, for the program SymbolTest:
 *
 * @code
 * m68k-amigaos-gcc -noixemul -IC -o SymbolTest Examples/SymbolTest.c C/benchbar_client.c
 * @endcode
 *
 * The use of a symbol:
 *
 * @code
 * static const struct BarMenuItem menu[] = { { 1, "Quit", 0 }, { 0, NULL, 0 } };
 * struct TagItem tags[] = { { BAR_Pixels, (ULONG)pixels }, { BAR_Hint, (ULONG)"Example" },
 *                           { BAR_Menu, (ULONG)menu }, { TAG_DONE, 0 } };
 * struct BarSymbol *symbol = bar_open("Example", tags, NULL);
 *
 * if (symbol) {
 *     BOOL done = FALSE;
 *     while (!done) {
 *         struct BarEvent event;
 *         ULONG got = Wait(bar_signal(symbol) | SIGBREAKF_CTRL_C);
 *
 *         if (got & SIGBREAKF_CTRL_C) done = TRUE;
 *         while (bar_event(symbol, &event)) {
 *             if (event.type == BAR_EV_MENU && event.value == 1) done = TRUE;
 *             if (event.type == BAR_EV_GONE) done = TRUE;
 *         }
 *     }
 *     bar_close(symbol);
 * }
 * @endcode
 *
 * Rules:
 * - A symbol belongs to the task that has opened it. Only this task may use
 *   it, and it has to call bar_close() before it ends.
 * - BenchBar copies everything before a function returns. Pixels, texts and
 *   menus may be changed or freed afterwards.
 * - BenchBar may be started, ended and started again at any time. A program
 *   that finds none, or gets #BAR_EV_GONE with #BAR_GONE_QUIT, should try
 *   again from time to time, about every five seconds.
 * - After #BAR_GONE_REMOVED the user does not want to see the symbol any more.
 *   A program that is only useful with its symbol should end.
 *
 * Sizes: the theme of the user decides whether symbols have 16, 24 or 32 pixels.
 * A program may always send a picture of 16 pixels: it is doubled for 32 and
 * centred for 24. For a better one it asks for bar_size() before bar_open(),
 * sends its pixels with #BAR_Size and draws them again after #BAR_EV_SIZE.
 * Files are always read in the right size. Unknown events are to be ignored.
 *
 * Applets: BenchBar can start such a program itself, if its file is in the
 * drawer Applets beside BenchBar or in SYS:Tools/Applets. The user chooses in
 * BenchBarPrefs which ones are started and in which order they are shown. For
 * this
 * - the symbol has the name of the file, shorter than #BAR_NAME_SIZE and
 *   without a comma;
 * - the program is started like from the Shell, without arguments. If it has
 *   tooltypes, it should read them nevertheless;
 * - it ends after #BAR_GONE_REMOVED, which it also gets when it is switched
 *   off or BenchBar ends, and if bar_open() fails with #BAR_EXISTS.
 *
 * Scripts use the ARexx port BENCHBAR instead, see benchbar_rexx.h.
 *
 * Copyright (c) 2026 André Gewert <agewert@ubergeek.de>
 * Released under the MIT License, see LICENSE.
 */
#ifndef BENCHBAR_H
#define BENCHBAR_H

#include <exec/types.h>
#include <exec/ports.h>
#include <utility/tagitem.h>

#define BAR_SYMBOL_SIZE 16      /**< usual width and height of a symbol, and the smallest one */
#define BAR_SIZE_MAX    32      /**< largest width and height of a symbol */
#define BAR_NAME_SIZE   32      /**< longest name of a symbol, with its end */
#define BAR_HINT_SIZE   80      /**< longest hint, with its end; more is cut off */
#define BAR_LABEL_SIZE  40      /**< longest label in a menu, with its end; more is cut off */
#define BAR_MENU_MAX    8       /**< most items of a menu; more are left out */

/** @name Attributes of a symbol, for bar_open() and bar_set() */
/** @{ */
#define BAR_Dummy       (TAG_USER + 0x42420000)     /**< first tag */

/**
 * @brief The picture as pixels.
 *
 * #BAR_Size lines of as many pixels, each an ULONG 0xAARRGGBB; alpha 0xFF is
 * opaque. On screens with up to 256 colours a pixel is either opaque
 * (from 0x80 on) or transparent.
 *
 * Type: const ULONG *.
 */
#define BAR_Pixels      (BAR_Dummy + 1)

/**
 * @brief The picture as a file: an icon or a picture for which there is a datatype.
 *
 * The full path, at most 255 characters. The file is read a moment later, so
 * a file that cannot be read is not reported; the symbol shows an empty
 * window then. The last one of this tag and #BAR_Pixels counts.
 *
 * Type: const char *.
 */
#define BAR_ImageFile   (BAR_Dummy + 2)

/**
 * @brief The hint that appears when the mouse rests on the symbol.
 *
 * ISO-8859-1. Type: const char *. Default: none.
 */
#define BAR_Hint        (BAR_Dummy + 3)

/**
 * @brief The context menu, drawn by BenchBar.
 *
 * An array of struct BarMenuItem that ends with a label of NULL. NULL instead
 * of the array takes the menu away. Without a menu a click with the right
 * button opens that of the bar.
 *
 * Type: const struct BarMenuItem *. Default: none.
 */
#define BAR_Menu        (BAR_Dummy + 4)

/**
 * @brief Width and height of the picture in #BAR_Pixels, in the same call.
 *
 * 16, 24 or 32; pixels with another size are ignored. If it is not the size in
 * which symbols are shown, see bar_size(), BenchBar fits the picture into that.
 *
 * Type: ULONG. Default: #BAR_SYMBOL_SIZE.
 */
#define BAR_Size        (BAR_Dummy + 5)

/**
 * @brief Whether a click with the left button opens the menu, too.
 *
 * For symbols whose main purpose is their menu. There is no #BAR_EV_CLICK then,
 * except while the symbol has no menu.
 *
 * Type: BOOL. Default: FALSE.
 */
#define BAR_ClickMenu   (BAR_Dummy + 6)
/** @} */

/** @name Flags of a menu item, BarMenuItem.flags */
/** @{ */
#define BAR_ITEM_DISABLED 1     /**< it cannot be chosen */
#define BAR_ITEM_LINE     2     /**< a separating line above it; not for the first item */
/** @} */

/** An item of a context menu. */
struct BarMenuItem {
    ULONG id;               /**< reported as BarEvent.value */
    const char *label;      /**< its text, ISO-8859-1; NULL ends the array */
    UWORD flags;            /**< #BAR_ITEM_DISABLED, #BAR_ITEM_LINE or 0 */
};

/** Kinds of events. */
enum BarEventType {
    BAR_EV_CLICK = 1,       /**< click with the left button; BarEvent.left and so on are set */
    BAR_EV_MENU,            /**< an item of the menu was chosen; BarEvent.value is its id */
    BAR_EV_GONE,            /**< the symbol does not exist any more; BarEvent.value is the
                                 reason, enum BarGone. Only bar_close() is left to be called */
    BAR_EV_SIZE             /**< symbols are shown in another size now, see bar_size();
                                 BarEvent.value is this size */
};

/** Reasons for #BAR_EV_GONE. */
enum BarGone {
    BAR_GONE_QUIT = 1,      /**< BenchBar has ended */
    BAR_GONE_REMOVED,       /**< the user has removed the symbol */
    BAR_GONE_CLOSED         /**< the program itself has closed it; never seen by bar_event() */
};

/**
 * @brief An event of a symbol.
 *
 * The place of a click is the part of the bar with the symbol, from the upper
 * edge of the bar to the lower one. So a window that ends at its upper edge is
 * not covered by the bar.
 */
struct BarEvent {
    ULONG type;             /**< enum BarEventType */
    ULONG value;            /**< depends on the type */
    WORD left;              /**< #BAR_EV_CLICK: left edge of its place on the Workbench screen */
    WORD top;               /**< its upper edge */
    WORD width;             /**< its width */
    WORD height;            /**< its height */
};

/** Results of the functions. */
enum BarResult {
    BAR_OK = 0,             /**< done */
    BAR_NOTRUNNING,         /**< BenchBar is not running */
    BAR_NOMEM,              /**< not enough memory */
    BAR_VERSION,            /**< BenchBar is too old for this program */
    BAR_UNKNOWN,            /**< BenchBar does not know the command */
    BAR_NOTFOUND,           /**< the symbol does not exist (any more), or the bar does not
                                 show the window */
    BAR_EXISTS,             /**< there is already a symbol with this name */
    BAR_FULL,               /**< there are too many symbols */
    BAR_BADARGS             /**< the name is missing or too long, or the like */
};

struct Window;

/** A symbol; its contents are private to benchbar_client.c. */
struct BarSymbol;

/**
 * @brief Show a symbol beside the clock.
 *
 * The user can switch the symbols off in the settings; the call succeeds
 * then, too, and the symbol appears once they are switched on.
 *
 * @param name Name of the symbol, not empty. It has to be unique, and the
 *             symbols are sorted by it, after those of the applets.
 * @param tags The attributes, may be NULL.
 * @param[out] result Why it failed (enum BarResult), may be NULL.
 * @return The symbol, for bar_close(), or NULL.
 */
struct BarSymbol *bar_open(const char *name, const struct TagItem *tags, LONG *result);

/**
 * @brief Change a symbol.
 * @param symbol The symbol.
 * @param tags The attributes to change; all others stay.
 * @return enum BarResult. After #BAR_NOTRUNNING and #BAR_NOTFOUND a
 *         #BAR_EV_GONE is to be expected.
 */
LONG bar_set(struct BarSymbol *symbol, const struct TagItem *tags);

/**
 * @brief Ask in which size symbols are shown.
 *
 * No symbol is necessary, and any task may call this.
 *
 * @return Width and height: 16, 24 or 32; #BAR_SYMBOL_SIZE if BenchBar is not running.
 */
LONG bar_size(void);

/**
 * @brief The signal that announces events.
 * @param symbol The symbol.
 * @return The signal mask for Wait().
 */
ULONG bar_signal(const struct BarSymbol *symbol);

/**
 * @brief Get the next event.
 *
 * Has to be called until it returns FALSE whenever the signal has arrived.
 *
 * @param symbol The symbol.
 * @param[out] event The event.
 * @return FALSE if there is none.
 */
BOOL bar_event(struct BarSymbol *symbol, struct BarEvent *event);

/**
 * @brief Remove a symbol and free it, also after #BAR_EV_GONE.
 * @param symbol The symbol, may be NULL.
 */
void bar_close(struct BarSymbol *symbol);

/**
 * @brief Report that a window needs the attention of the user, or does not any more.
 *
 * Its button is highlighted until the user activates the window or it is
 * closed. Nothing happens if it is active already, or if the user has
 * switched this off in the settings. No symbol is necessary, and any task may
 * call this.
 *
 * To be used sparingly: when a long job is done, or an answer is needed.
 *
 * @param window The window, on the Workbench screen. The pointer is only
 *               compared, so a window that was closed does no harm.
 * @param on FALSE to end the highlighting.
 * @return enum BarResult; #BAR_NOTFOUND if the bar does not show the window.
 */
LONG bar_attention(const struct Window *window, BOOL on);

/** @name Protocol
 * Only for those who cannot use benchbar_client.c. The messages go to the
 * port #BAR_PORT, which has to be looked for under Forbid() each time.
 * BenchBar replies at once, except to #BAR_CMD_WAIT: it keeps this message
 * until there is an event, or until the symbol does not exist any more. It
 * sends nothing on its own. A second #BAR_CMD_WAIT for the same symbol is
 * refused with #BAR_BADARGS.
 */
/** @{ */
#define BAR_PORT        "BenchBar.server"   /**< name of the port */
#define BAR_PROTOCOL    1                   /**< BarMessage.version */

/** Commands. */
enum BarCommand {
    BAR_CMD_OPEN = 1,       /**< BarMessage.name, tags; sets BarMessage.symbol */
    BAR_CMD_SET,            /**< BarMessage.symbol, tags */
    BAR_CMD_WAIT,           /**< BarMessage.symbol; sets BarMessage.event */
    BAR_CMD_CLOSE,          /**< BarMessage.symbol; a waiting #BAR_CMD_WAIT is replied first */
    BAR_CMD_ATTENTION,      /**< BarMessage.window, on */
    BAR_CMD_SIZE            /**< sets BarEvent.value of BarMessage.event, see bar_size() */
};

/** A message to BenchBar. */
struct BarMessage {
    struct Message msg;             /**< for exec, with a reply port */
    UWORD version;                  /**< #BAR_PROTOCOL */
    UWORD command;                  /**< enum BarCommand */
    LONG result;                    /**< answer: enum BarResult */
    struct Task *task;              /**< the sender; the symbol disappears with it */
    ULONG symbol;                   /**< number of the symbol, given by BenchBar */
    const char *name;               /**< name of the symbol */
    const struct TagItem *tags;     /**< its attributes, may be NULL */
    struct BarEvent event;          /**< answer to #BAR_CMD_WAIT and #BAR_CMD_SIZE */
    const struct Window *window;    /**< #BAR_CMD_ATTENTION: the window */
    LONG on;                        /**< #BAR_CMD_ATTENTION: whether it needs attention */
};
/** @} */

#endif

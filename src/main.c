/**
 * @file main.c
 * @brief Program start: libraries and classes, Shell and Workbench arguments, the main loop's set-up and clean-up.
 */
#include "editor.h"

#include <dos/dos.h>
#include <dos/dosextens.h>
#include <exec/execbase.h>
#include <graphics/gfxbase.h>
#include <intuition/intuitionbase.h>
#include <proto/dos.h>
#include <proto/exec.h>
#include <proto/intuition.h>
#include <proto/graphics.h>
#include <clib/alib_protos.h>
#include <gadgets/dirtree.h>
#include <gadgets/minimap.h>

#include <stdio.h>
#include <string.h>

struct Library *AslBase = NULL;
struct Library *GadToolsBase = NULL;
struct Library *IconBase = NULL;
struct Library *UtilityBase = NULL;
struct Library *WindowBase = NULL;
struct Library *LayoutBase = NULL;
struct Library *ClickTabBase = NULL;
struct Library *TextFieldBase = NULL;
struct Library *ButtonBase = NULL;
struct Library *BitMapBase = NULL;
struct Library *DirTreeBase = NULL;
struct Library *MinimapBase = NULL;
struct Library *ScrollerBase = NULL;
struct Library *SpeedBarBase = NULL;
struct Library *LabelBase = NULL;
struct Library *SpaceBase = NULL;
/* Optional: without it the toolbar has no overflow list. */
struct Library *ChooserBase = NULL;
/* Opened when a font is needed: title of splash/About, small toolbar font. */
struct Library *DiskfontBase = NULL;

/** Version string for the Version command. */
static const char version_tag[] __attribute__((used)) = "$VER: " APP_NAME " " APP_VERSION;
/**
 * intuition.library as the startup code opened it, restored at the end.
 */
static struct IntuitionBase *old_intuition_base;
/**
 * graphics.library as the startup code opened it, restored at the end.
 */
static struct GfxBase *old_gfx_base;
/**
 * TinyDev was started from the Workbench (errors go to requesters).
 */
static int workbench_launch;

/** libnix (linked with -Wl,-u,___stkinit): the startup code swaps to a stack
 * of this size if the current one is smaller. From the Workbench a program
 * often gets only 4 KB, too little for ReAction, ASL and the gadget classes,
 * which run on this stack while they render. */
unsigned long __stack = 32768;

/**
 * @brief Report a failed library or class open to the user.
 *
 * Always writes a message to stderr. When the program was started from
 * Workbench and intuition.library is available, the same message is also
 * shown in an EasyRequest so a GUI user sees the failure.
 *
 * @param name The name of the library or class that failed to open.
 * @param version The minimum required version reported to the user.
 */
static void report_library_error(const char *name, ULONG version)
{
    char message[160];
    splash_close();                     /* not over the requester */
    snprintf(message, sizeof(message), S(MSG_ERR_LIBRARY), name, (unsigned long)version);
    fprintf(stderr, "%s\n", message);
    if (workbench_launch && IntuitionBase != NULL) {
        struct EasyStruct requester = {
            sizeof(requester), 0, (STRPTR)S(MSG_STARTUP_ERROR), message, (STRPTR)S(MSG_OK)
        };
        EasyRequestArgs(NULL, &requester, NULL, NULL);
    }
}

/**
 * @brief Open one library/class and report failure if it cannot be opened.
 *
 * @param base Address of the library base pointer to fill in.
 * @param name The library or class name to open.
 * @param version The minimum required version.
 * @return Non-zero on success, zero if the library could not be opened.
 */
static int open_one(struct Library **base, const char *name, ULONG version)
{
    *base = OpenLibrary(name, version);
    if (*base == NULL) report_library_error(name, version);
    return *base != NULL;
}

/**
 * @brief Open one of TinyDev's own gadget classes (external/reaction_gadgets/).
 *
 * An installed class (LIBS:/SYS:Classes/Gadgets/, or one already in memory)
 * is preferred; otherwise the copy next to the program is used
 * (PROGDIR:Classes/Gadgets/, where the build puts it). Note that an old
 * installed version therefore hides a newer build.
 *
 * @param base Address of the library base pointer to fill in.
 * @param name The class file name, e.g. "dirtree.gadget".
 * @param version The minimum required version.
 * @return Non-zero on success, zero if the class could not be opened.
 */
static int open_class(struct Library **base, const char *name, ULONG version)
{
    char path[64];
    snprintf(path, sizeof(path), "gadgets/%s", name);
    *base = OpenLibrary(path, version);
    if (*base == NULL) {
        snprintf(path, sizeof(path), "PROGDIR:Classes/Gadgets/%s", name);
        *base = OpenLibrary(path, version);
    }
    if (*base == NULL) {
        snprintf(path, sizeof(path), "gadgets/%s", name);
        report_library_error(path, version);
    }
    return *base != NULL;
}

int app_open_core(int from_workbench)
{
    struct Library *base;
    workbench_launch = from_workbench;
    old_intuition_base = IntuitionBase; old_gfx_base = GfxBase;
    base = OpenLibrary("intuition.library", 47);
    if (base == NULL) { report_library_error("intuition.library", 47); return 0; }
    IntuitionBase = (struct IntuitionBase *)base;
    base = OpenLibrary("graphics.library", 47);
    if (base == NULL) { report_library_error("graphics.library", 47); return 0; }
    GfxBase = (struct GfxBase *)base;
    if (DOSBase == NULL || DOSBase->dl_lib.lib_Version < 47) {
        report_library_error("dos.library", 47); return 0;
    }
    return open_one(&UtilityBase, "utility.library", 47) &&
           open_one(&IconBase, "icon.library", 47);
}

int app_open_classes(void)
{
    return open_one(&AslBase, "asl.library", 47) &&
           open_one(&GadToolsBase, "gadtools.library", 47) &&
           open_one(&WindowBase, "window.class", 47) &&
           open_one(&LayoutBase, "gadgets/layout.gadget", 47) &&
           open_one(&ButtonBase, "gadgets/button.gadget", 47) &&
           open_one(&BitMapBase, "images/bitmap.image", 47) &&
           open_one(&ScrollerBase, "gadgets/scroller.gadget", 47) &&
           open_one(&SpeedBarBase, "gadgets/speedbar.gadget", 47) &&
           open_one(&LabelBase, "images/label.image", 47) &&
           open_one(&SpaceBase, "gadgets/space.gadget", 47) &&
           (ChooserBase = OpenLibrary("gadgets/chooser.gadget", 47), 1) &&
           open_class(&DirTreeBase, "dirtree.gadget", DIRTREE_VERSION) &&
           open_class(&MinimapBase, "minimap.gadget", MINIMAP_VERSION) &&
           open_one(&ClickTabBase, "gadgets/clicktab.gadget", 47) &&
           open_one(&TextFieldBase, "gadgets/texteditor.gadget", 47);
}

/**
 * @brief Close a library and clear its base.
 * @param x The base (may be NULL).
 */
#define CLOSE_BASE(x) do { if ((x) != NULL) { CloseLibrary((x)); (x) = NULL; } } while (0)

void app_close_libraries(void)
{
    prefs_cleanup();
    locale_close();
    CLOSE_BASE(TextFieldBase); CLOSE_BASE(ClickTabBase); CLOSE_BASE(DirTreeBase); CLOSE_BASE(MinimapBase);
    CLOSE_BASE(ScrollerBase); CLOSE_BASE(SpeedBarBase); CLOSE_BASE(LabelBase); CLOSE_BASE(SpaceBase);
    CLOSE_BASE(ChooserBase); CLOSE_BASE(BitMapBase);
    CLOSE_BASE(ButtonBase); CLOSE_BASE(LayoutBase);
    CLOSE_BASE(WindowBase); CLOSE_BASE(IconBase); CLOSE_BASE(GadToolsBase);
    CLOSE_BASE(AslBase); CLOSE_BASE(UtilityBase); CLOSE_BASE(DiskfontBase);
    if (GfxBase != NULL && GfxBase != old_gfx_base) CloseLibrary((struct Library *)GfxBase);
    if (IntuitionBase != NULL && IntuitionBase != old_intuition_base) CloseLibrary((struct Library *)IntuitionBase);
    GfxBase = old_gfx_base; IntuitionBase = old_intuition_base;
#undef CLOSE_BASE
}

/**
 * @brief Open every file named on the Shell/CLI command line.
 *
 * @param app The application state.
 * @param argc The CLI argument count.
 * @param argv The CLI argument vector; entries 1..argc-1 are opened as files.
 */
static void open_cli_files(EditorApp *app, int argc, char **argv)
{
    int i;
    for (i = 1; i < argc; ++i) document_open(app, argv[i]);
}

/**
 * @brief Open every file passed as a Workbench startup argument.
 *
 * Resolves each WBArg lock/name pair into a full path and opens it. A path
 * that is too long is reported through ui_error() and skipped.
 *
 * @param app The application state.
 * @param startup The Workbench startup message.
 */
static void open_workbench_files(EditorApp *app, struct WBStartup *startup)
{
    LONG i; char path[EDITOR_PATH_MAX];
    for (i = 1; i < startup->sm_NumArgs; ++i) {
        struct WBArg *arg = &startup->sm_ArgList[i];
        if (!NameFromLock(arg->wa_Lock, path, sizeof(path)) ||
            !AddPart(path, arg->wa_Name, sizeof(path)))
            ui_error(app, S(MSG_OPEN_FAILED), S(MSG_ERR_WBARG));
        else document_open(app, path);
    }
}

/**
 * @brief Open the project of the last session (setting "lastproject"),
 *        if its drawer still exists.
 *
 * Checked with a lock first, without DOS requesters, so a drawer on a
 * volume that is not mounted is skipped quietly.
 *
 * @param app The application state.
 */
static void reopen_project(EditorApp *app)
{
    struct Process *me = (struct Process *)FindTask(NULL);
    APTR old_window = me->pr_WindowPtr;
    BPTR lock;
    if (app->settings.lastproject[0] == '\0') return;
    me->pr_WindowPtr = (APTR)-1;
    lock = Lock((STRPTR)app->settings.lastproject, ACCESS_READ);
    me->pr_WindowPtr = old_window;
    if (lock == 0) return;
    UnLock(lock);
    tree_open_project(app, app->settings.lastproject);
}

/**
 * @brief Remember the project open at the end of the session (or none)
 *        in PROGDIR:TinyDev.json for the setting "reopenproject".
 * @param app The application state.
 */
static void remember_project(EditorApp *app)
{
    char root[EDITOR_PATH_MAX];
    if (app->tree == NULL || !tree_project_root(app, root, sizeof(root))) root[0] = '\0';
    if (strcmp(root, app->settings.lastproject) != 0) settings_save_lastproject(root);
}

/**
 * @brief Program entry point for both Shell and Workbench launches.
 *
 * Initialises the application state, opens the required libraries, allocates
 * the live-scroll signal, creates the ReAction window and opens any files
 * requested on the command line (or via Workbench). If no document ends up
 * open, a fresh empty one is created. Finally runs the event loop and tears
 * everything down on exit. A Workbench launch is detected by @p argc being 0,
 * in which case @p argv is really a struct WBStartup pointer.
 *
 * @param argc The argument count, or 0 when started from Workbench.
 * @param argv The argument vector, or the WBStartup message when @p argc is 0.
 * @return 0 on success, or a non-zero DOS return code on startup failure.
 */
int main(int argc, char **argv)
{
    EditorApp app; int status = 20, ft_ok = 1;
    memset(&app, 0, sizeof(app));
    app.scroll_signal = -1;
    NewList(&app.documents); NewList(&app.tab_nodes);
    settings_default(&app.settings);
    filetypes_init(&app.filetypes);
    if (!app_open_core(argc == 0)) goto done;
    locale_open();
    settings_load(&app.settings, argc, argv);
    /* the view at the start; the View menu changes it for the session */
    app.tree_visible = app.settings.foldertree;
    app.minimap_visible = app.settings.minimap;
    ft_ok = ftprefs_load(&app);
    /* steps of the progress bar: the classes, the toolbar buttons, the window */
    if (app.settings.splash)
        splash_open(app.settings.icon_name, 1 + toolbar_tool_count() + 1);
    splash_status(S(MSG_SPLASH_CLASSES));
    if (!app_open_classes()) goto done;
    splash_step();
    app.scroll_signal = AllocSignal(-1);
    if (app.scroll_signal < 0) {
        fprintf(stderr, "TinyDev: no free signal for live scrolling\n");
        goto done;
    }
    if (!ui_create(&app)) { fprintf(stderr, "TinyDev: could not create the ReAction window\n"); goto done; }
    if (argc == 0) open_workbench_files(&app, (struct WBStartup *)argv);
    else open_cli_files(&app, argc, argv);
    /* not "no documents": ui_create() has made an empty one already */
    if (app.settings.reopen &&
        (argc == 0 ? ((struct WBStartup *)argv)->sm_NumArgs <= 1 : argc <= 1))
        reopen_project(&app);
    if (IsListEmpty(&app.documents)) document_new(&app);
    if (!ft_ok) ui_error(&app, APP_NAME, S(MSG_ERR_FTPREFS_READ));
    scoutlink_start(&app);
    ui_run(&app); status = 0;
    remember_project(&app);
done:
    splash_close();
    ui_destroy(&app);
    if (app.scroll_signal >= 0) FreeSignal((BYTE)app.scroll_signal);
    app_close_libraries();
    filetypes_clear(&app.filetypes);
    return status;
}

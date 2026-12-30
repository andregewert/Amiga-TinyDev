/**
 * @file appprefs.h
 * @brief Portable reader and writer of TinyDev's global settings
 *        (the "settings" of PROGDIR:TinyDev.json).
 */
#ifndef TINYDEV_APPPREFS_H
#define TINYDEV_APPPREFS_H

/*
 * TinyDev keeps all its global settings in PROGDIR:TinyDev.json, next to
 * the settings per file type (filetypes.h), not in the tool types of its
 * icon: an update may replace the icon, and the file holds every value,
 * defaults included, so it shows what can be set. No Amiga headers, so
 * the host tests can use it. The project settings are elsewhere
 * (projconf.h).
 *
 *   "settings": {
 *     "splash": true,
 *     "reopenproject": false,
 *     "lastproject": "",
 *     "prefspage": "general",
 *     "scout": true,
 *     "toolbar": { "show": "images", "frames": false },
 *     "window": { "left": -1, "top": -1, "width": 0, "height": 0 },
 *     "view": { "foldertree": true, "minimap": false, "showinfo": false,
 *               "scrollplain": false },
 *     "toolwindows": {
 *       "bookmarks": { "open": false, "left": -1, "top": -1, "width": 0, "height": 0 },
 *       "output": { ... }, "symbols": { ... }, "problems": { ... }
 *     },
 *     "tempdir": "T:",
 *     "shellwindow": "CON:",
 *     "outputfont": { "name": "", "size": 0 },
 *     "projectdir": "",
 *     "author": "",
 *     "authormail": "",
 *     "git": { "enabled": false, "command": "am-git",
 *              "colours": { "untracked": "#006400", "staged": "#0030B0", ... } },
 *     "colours": { "text": "#000000", "keyword": "#0030D0", ... }
 *   }
 *
 * - "splash": the splash window while starting;
 * - "reopenproject": open the project of the last session at the start
 *   (when no files are given);
 * - "lastproject": the project (the folder tree's root) open when TinyDev
 *   last quit, "" for none; written at the end of every session;
 * - "prefspage": the page the settings window showed when it was last
 *   closed, opened again next time if it is there ("general", "colours",
 *   "toolbar", "project", "advanced", "git", "filetypes", "standard" or
 *   "language/<id>" with a language of Scout);
 * - "scout": analyse the sources with TinyDev-Scout;
 * - "toolbar": what its buttons show ("images", "both" or "text", at the
 *   next start) and frames around them;
 * - "window": the main window at the start; width and height 0 are
 *   automatic, left and top -1 centre it;
 * - "view": the view at the start (the View menu changes it for the
 *   session only), whether the folder tree shows .info files and whether
 *   the highlighting pauses while a scroller or the minimap is dragged;
 * - "toolwindows": the tool windows as View/Snapshot Tool Windows left
 *   them: open at the start, and their box (width 0: placed beside or
 *   below the main window);
 * - "tempdir": the drawer of the temporary files;
 * - "shellwindow": the console of Project/New Shell, a handler (CON:) or
 *   a whole window;
 * - "outputfont": the font of the output window's lines, a name with
 *   ".font" and a size; "" (or size 0) is the system default text font,
 *   the one Font preferences set for "System Default Text";
 * - "projectdir": the drawer suggested for new projects ("" = the parent
 *   of the current project);
 * - "author", "authormail": the author filled into templates;
 * - "git": the git integration through am-git: on or off, and the
 *   command that runs am-git (a name in the command path or a path; ""
 *   keeps "am-git"), and the colours of the git states in the folder tree
 *   ("#RRGGBB", keys untracked, staged, modified and conflict); am-git's
 *   own settings are environment variables, not kept here;
 * - "notify": messages about the end of Build and of git's Fetch, Pull,
 *   Push and Clone, while no window of TinyDev is active: when ("never",
 *   "errors" or "always"), "minseconds", the shortest run that is
 *   reported, "herald", with the notification server Herald, and
 *   "pixoo", on a Pixoo display through the command PixooCtl of PixooLib:
 *   "enabled", the display's address "host", the "command", the "seconds"
 *   the message stays and the channel shown "after" it ("previous",
 *   "clock", "cloud", "visualizer", "custom" or "stay" for none);
 * - "colours": the colours of the highlighting, "#RRGGBB", with the keys
 *   text, keyword, string, comment, preprocessor, type, function, macro,
 *   constant and variable.
 * Missing keys and wrong values keep the defaults. Other keys, in the file
 * and in "settings", are kept by appprefs_format().
 */

/** What the toolbar buttons show. */
enum ToolbarMode {
    TBMODE_IMAGES = 0,  /**< images (the default) */
    TBMODE_BOTH,        /**< images with a text below */
    TBMODE_TEXT,        /**< text only, no images are loaded */
    TBMODE_COUNT        /**< number of modes */
};

/** Which runs a notification reports the end of. */
enum NotifyWhen {
    NOTIFY_NEVER = 0,   /**< none */
    NOTIFY_ERRORS,      /**< those that failed */
    NOTIFY_ALWAYS,      /**< all (the default) */
    NOTIFY_COUNT        /**< number of choices */
};

/** What the Pixoo shows after a message. */
enum PixooAfter {
    PIXOO_PREVIOUS = 0, /**< the channel it showed before (the default) */
    PIXOO_CLOCK,        /**< the clock face (channel 0) */
    PIXOO_CLOUD,        /**< the cloud channel (1) */
    PIXOO_VISUALIZER,   /**< the visualizer (2) */
    PIXOO_CUSTOM,       /**< the custom channel (3) */
    PIXOO_STAY,         /**< still the message */
    PIXOO_AFTER_COUNT   /**< number of choices */
};

/** Configurable colours of the editor (syntax highlighting), in this order:
 *  the order of SyntaxStyle (syntax.h). */
enum SettingsColour {
    SCOL_TEXT = 0,      /**< normal text */
    SCOL_KEYWORD,       /**< keywords */
    SCOL_STRING,        /**< strings */
    SCOL_COMMENT,       /**< comments */
    SCOL_PREPROCESSOR,  /**< preprocessor lines */
    SCOL_TYPE,          /**< types */
    SCOL_FUNCTION,      /**< functions */
    SCOL_MACRO,         /**< macros */
    SCOL_CONSTANT,      /**< constants and numbers */
    SCOL_VARIABLE,      /**< parameters and script variables */
    SCOL_COUNT          /**< number of colours */
};

/** Colours of the git states in the folder tree, in this order (the
 *  order of GitState in gitstatus.h, from GIT_ST_UNTRACKED on). */
enum SettingsGitColour {
    GITCOL_UNTRACKED = 0,   /**< files not in the repository */
    GITCOL_STAGED,          /**< changes in the index only */
    GITCOL_MODIFIED,        /**< changes in the work tree */
    GITCOL_CONFLICT,        /**< unmerged files */
    GITCOL_COUNT            /**< number of colours */
};

/** TinyDev's global settings, edited in the settings window. */
typedef struct Settings {
    int tbmode;         /**< ToolbarMode, takes effect at the next start */
    int tbframes;       /**< frames around the toolbar buttons */
    int splash;         /**< splash window while starting */
    int reopen;         /**< open the last project at the start */
    char lastproject[256]; /**< the project open when TinyDev last quit; "" = none */
    char prefspage[64];    /**< the settings window's page when last closed ("" = the first) */
    int foldertree;     /**< folder tree shown at the start */
    int minimap;        /**< minimap shown at the start */
    int showinfo;       /**< the folder tree shows .info files */
    int scrollplain;    /**< no highlighting while a scroller or the minimap is dragged */
    long winwidth;      /**< width of the main window at the start: 0 = automatic */
    long winheight;     /**< its height: 0 = automatic */
    long winleft;       /**< its left edge: -1 = centred */
    long wintop;        /**< its top edge: -1 = centred */
    unsigned long colours[SCOL_COUNT];  /**< 0xRRGGBB, SettingsColour order */
    long bmwin[4];      /**< bookmark list as snapshot: left, top, width, height; width 0 = automatic */
    int bmlist;         /**< bookmark list open at the start */
    long outwin[4];     /**< output window as snapshot; width 0 = automatic */
    int outlist;        /**< output window open at the start */
    long symwin[4];     /**< symbol list as snapshot; width 0 = automatic */
    int symlist;        /**< symbol list open at the start */
    long diagwin[4];    /**< problem list as snapshot; width 0 = automatic */
    int diaglist;       /**< problem list open at the start */
    int scout;          /**< analyse the sources with TinyDev-Scout */
    char tempdir[256];  /**< drawer of the temporary files (default T:) */
    char shellwindow[256]; /**< console of Project/New Shell: a handler (CON:) or a whole window */
    char outfont[64];      /**< font of the output window ("name.font"); "" = the system default text font */
    long outfontsize;      /**< its size; 0 = the system default text font */
    char projectdir[256];  /**< drawer suggested for new projects; "" = the current project's parent */
    char author[128];      /**< the author for templates, Sprout's AUTHOR */
    char authormail[128];  /**< the author's e-mail address, Sprout's AUTHORMAIL */
    int git;               /**< the git integration through am-git is on */
    char gitcommand[256];  /**< the command that runs am-git (default "am-git") */
    unsigned long gitcolours[GITCOL_COUNT]; /**< 0xRRGGBB, SettingsGitColour order */
    int notify;            /**< NotifyWhen: the runs reported */
    long notifysecs;       /**< the shortest run reported, in seconds (default 10) */
    int herald;            /**< report with the notification server Herald */
    int pixoo;             /**< report on a Pixoo display */
    char pixoohost[64];    /**< its address or name in the network */
    char pixoocommand[256]; /**< the command that draws on it (default "PixooCtl") */
    long pixooseconds;     /**< how long the message stays, in seconds (default 15) */
    int pixooafter;        /**< PixooAfter: what it shows then */
    char icon_name[300];   /**< program icon without .info, for splash, About and AppIcon (not saved) */
} Settings;

/** Default colours, SettingsColour order. */
extern const unsigned long settings_default_colours[SCOL_COUNT];
/** Default colours of the git states, SettingsGitColour order. */
extern const unsigned long settings_default_gitcolours[GITCOL_COUNT];

/**
 * @brief Set the default settings.
 * @param s The settings to fill in.
 */
void settings_default(Settings *s);

/**
 * @brief Read the "settings" of TinyDev.json over settings.
 *
 * A file without "settings" leaves them as they are; missing keys and
 * wrong values keep theirs. icon_name is never touched.
 *
 * @param s The settings, usually preset with settings_default().
 * @param json The file's text.
 * @return 1 on success, 0 if the text is no JSON object.
 */
int appprefs_parse(Settings *s, const char *json);

/**
 * @brief Write the settings into the text of TinyDev.json.
 *
 * Every setting is written, defaults included. The rest of the old text
 * (the file types, unknown keys) is kept; without an old text a new file
 * is made.
 *
 * @param s The settings.
 * @param old_json The old file's text, or NULL/"" for a new file.
 * @return The new text (free() it), or NULL if out of memory or the old
 *         text is no JSON object.
 */
char *appprefs_format(const Settings *s, const char *old_json);

#endif

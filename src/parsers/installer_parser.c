/**
 * @file installer_parser.c
 * @brief The analysis of the Installer parser of Scout: the script as a flat
 *        tree of clauses, then the definitions, then the checks.
 *
 * An Installer script consists of clauses "(name argument ...)". Strings are
 * in single or double quotes, may go over several lines and know escapes
 * with a backslash; ';' starts a comment; numbers may start with '$' or
 * '%'; every other sequence of characters is a symbol. A clause starting
 * with a string is a format string with its arguments, one starting with a
 * clause a sequence of statements.
 *
 * The tables follow the Installer documentation (1.24 and 43), the notes on
 * the changes of V44 and the words in the Installer 47.19 of AmigaOS 3.2.
 */
#include "installer_parser.h"

#include <stdlib.h>
#include <string.h>

int (*installer_parser_should_stop)(void) = NULL;

#define NAME_BUCKETS    251     /**< hash chains of the names */
#define STOP_INTERVAL   1024    /**< items between two installer_parser_should_stop() */
#define DETAIL_MAX      60      /**< longest detail of a symbol */
#define ANY             99      /**< no limit to the number of arguments */

/** @name What is known about a command */
/** @{ */
#define C_CONTROL   1   /**< a control word, class "keyword" of the lexical rules */
#define C_PROMPT    2   /**< needs (prompt ...) */
#define C_CHOICES   4   /**< needs (choices ...) */
#define C_SOURCE    8   /**< needs (source ...) */
#define C_DEST      16  /**< needs (dest ...) */
#define C_V44       32  /**< missing in the Installer 47 of AmigaOS 3.2 */
/** @} */

/** The parameters of most statements that change something. */
#define P_ACTION "prompt help confirm safe "

/** A command of the language. */
typedef struct Command {
    const char *name;   /**< its name, in lower case */
    int min_args;       /**< fewest arguments, without the parameters */
    int max_args;       /**< most arguments, or ANY */
    int flags;          /**< C_ flags */
    const char *params; /**< its parameters, each followed by a space; NULL: takes none */
} Command;

/** The commands, sorted by name. */
static const Command commands[] = {
    { "*",             1, ANY, 0, NULL },
    { "+",             1, ANY, 0, NULL },
    { "-",             2, 2,   0, NULL },
    { "/",             2, 2,   0, NULL },
    { "<",             2, 2,   0, NULL },
    { "<=",            2, 2,   0, NULL },
    { "<>",            2, 2,   0, NULL },
    { "=",             2, 2,   0, NULL },
    { ">",             2, 2,   0, NULL },
    { ">=",            2, 2,   0, NULL },
    { "abort",         0, ANY, C_CONTROL, NULL },
    { "and",           2, ANY, C_CONTROL, NULL },
    { "askbool",       0, 0,   C_PROMPT, "prompt help default choices " },
    { "askchoice",     0, 0,   C_PROMPT | C_CHOICES, "prompt help default choices " },
    { "askdir",        0, 0,   C_PROMPT, "prompt help default newpath disk assigns " },
    { "askdisk",       0, 0,   C_PROMPT | C_DEST, "prompt help dest newname disk assigns " },
    { "askfile",       0, 0,   C_PROMPT, "prompt help default newpath disk assigns pattern " },
    { "asknumber",     0, 0,   C_PROMPT, "prompt help default range " },
    { "askoptions",    0, 0,   C_PROMPT | C_CHOICES, "prompt help default choices " },
    { "askstring",     0, 0,   C_PROMPT, "prompt help default " },
    { "bitand",        2, ANY, 0, NULL },
    { "bitnot",        1, 1,   0, NULL },
    { "bitor",         2, ANY, 0, NULL },
    { "bitxor",        2, ANY, 0, NULL },
    { "cat",           1, ANY, 0, NULL },
    { "closemedia",    1, 1,   0, NULL },
    { "closewbobject", 1, ANY, 0, P_ACTION },
    { "complete",      1, 1,   0, NULL },
    { "copyfiles",     0, 0,   C_SOURCE | C_DEST,
      P_ACTION "source dest newname choices all pattern files infos fonts optional delopts nogauge " },
    { "copylib",       0, 0,   C_SOURCE | C_DEST,
      P_ACTION "source dest newname infos optional delopts nogauge " },
    { "database",      1, 2,   0, NULL },
    { "debug",         0, ANY, 0, NULL },
    { "delete",        1, ANY, 0, P_ACTION "infos optional delopts all " },
    { "earlier",       2, 2,   0, NULL },
    { "effect",        2, 4,   0, NULL },
    { "execute",       1, ANY, 0, P_ACTION },
    { "exists",        1, 1,   0, "noreq " },
    { "exit",          0, ANY, C_CONTROL, "quiet " },
    { "expandpath",    1, 1,   0, NULL },
    { "fileonly",      1, 1,   0, NULL },
    { "foreach",       3, ANY, C_CONTROL, NULL },
    { "getassign",     1, 2,   0, NULL },
    { "getdevice",     1, 1,   0, NULL },
    { "getdiskspace",  1, 2,   0, NULL },
    { "getenv",        1, 1,   0, NULL },
    { "getsize",       1, 1,   0, NULL },
    { "getsum",        1, 1,   0, NULL },
    { "getversion",    0, 1,   0, "resident " },
    { "iconinfo",      0, 0,   C_DEST, "dest gettooltype getdefaulttool getstack getposition " },
    { "if",            2, 3,   C_CONTROL, NULL },
    { "in",            2, ANY, 0, NULL },
    { "makeassign",    1, 2,   0, "safe " },
    { "makedir",       1, 1,   0, P_ACTION "infos " },
    { "message",       1, ANY, 0, "prompt help all " },
    { "not",           1, 1,   C_CONTROL, NULL },
    { "onerror",       1, ANY, C_CONTROL, NULL },
    { "openwbobject",  1, ANY, 0, P_ACTION },
    { "or",            2, ANY, C_CONTROL, NULL },
    { "pathonly",      1, 1,   0, NULL },
    { "patmatch",      2, 2,   0, NULL },
    { "procedure",     2, ANY, C_CONTROL, NULL },
    { "protect",       1, 3,   0, "safe " },
    { "querydisplay",  2, 2,   0, NULL },
    { "reboot",        0, 0,   0, P_ACTION },
    { "rename",        2, 2,   0, P_ACTION "disk " },
    { "retrace",       0, 0,   C_CONTROL | C_V44, NULL },
    { "rexx",          1, ANY, 0, P_ACTION },
    { "run",           1, ANY, 0, P_ACTION },
    { "select",        2, ANY, C_CONTROL, NULL },
    { "set",           2, ANY, C_CONTROL, NULL },
    { "setmedia",      2, ANY, 0, NULL },
    { "shiftleft",     2, 2,   0, NULL },
    { "shiftright",    2, 2,   0, NULL },
    { "showmedia",     4, ANY, 0, NULL },
    { "showwbobject",  1, 1,   0, P_ACTION },
    { "startup",       1, 1,   0, P_ACTION "command " },
    { "strlen",        1, 1,   0, NULL },
    { "substr",        2, 3,   0, NULL },
    { "symbolset",     2, ANY, C_CONTROL, NULL },
    { "symbolval",     1, 1,   0, NULL },
    { "tackon",        2, 2,   0, NULL },
    { "textfile",      0, 0,   C_DEST, P_ACTION "dest append include " },
    { "tooltype",      0, 0,   C_DEST,
      P_ACTION "dest settooltype setdefaulttool setstack setposition noposition swapcolors " },
    { "trace",         0, 0,   C_CONTROL | C_V44, NULL },
    { "transcript",    1, ANY, 0, NULL },
    { "trap",          2, ANY, C_CONTROL, NULL },
    { "until",         1, ANY, C_CONTROL, NULL },
    { "user",          1, 1,   0, NULL },
    { "welcome",       0, ANY, 0, NULL },
    { "while",         1, ANY, C_CONTROL, NULL },
    { "working",       0, ANY, 0, NULL },
    { "xor",           2, ANY, C_CONTROL, NULL }
};

/** A parameter of statements. */
typedef struct Param {
    const char *name;   /**< its name, in lower case */
    int min_args;       /**< fewest arguments */
    int max_args;       /**< most arguments, or ANY */
    int anywhere;       /**< allowed everywhere: not documented where, V44 only, or a statement too */
} Param;

/** The parameters, sorted by name. */
static const Param params[] = {
    { "all",            0, 0,   0 },
    { "append",         1, ANY, 0 },
    { "assigns",        0, 0,   0 },
    { "back",           1, ANY, 1 },
    { "choices",        1, ANY, 0 },
    { "command",        1, ANY, 0 },
    { "compression",    0, ANY, 1 },
    { "confirm",        0, 1,   0 },
    { "default",        1, 1,   0 },
    { "delopts",        0, ANY, 1 },
    { "dest",           1, 1,   0 },
    { "disk",           0, 0,   0 },
    { "files",          0, 0,   0 },
    { "fonts",          0, 0,   0 },
    { "getdefaulttool", 1, 1,   0 },
    { "getposition",    2, 2,   0 },
    { "getstack",       1, 1,   0 },
    { "gettooltype",    2, 2,   0 },
    { "help",           1, ANY, 0 },
    { "include",        1, 1,   0 },
    { "infos",          0, 0,   0 },
    { "newname",        1, 1,   0 },
    { "newpath",        0, 0,   0 },
    { "nogauge",        0, 0,   0 },
    { "noposition",     0, 0,   0 },
    { "noreq",          0, 0,   0 },
    { "optional",       0, ANY, 0 },
    { "pattern",        1, 1,   0 },
    { "prompt",         1, ANY, 0 },
    { "quiet",          0, 0,   0 },
    { "range",          2, 2,   0 },
    { "resident",       0, 0,   0 },
    { "safe",           0, 0,   0 },
    { "setdefaulttool", 1, 1,   0 },
    { "setposition",    2, 2,   0 },
    { "setstack",       1, 1,   0 },
    { "settooltype",    1, 2,   0 },
    { "source",         1, 1,   0 },
    { "swapcolors",     0, 0,   0 }
};

/** The Installer's own variables, sorted by name. */
static const char *const system_variables[] = {
    "@abort-button", "@app-name", "@askchoice-help", "@askdir-help", "@askdisk-help", "@askfile-help",
    "@asknumber-help", "@askoptions-help", "@askstring-help", "@copyfiles-help", "@copylib-help",
    "@default-dest", "@each-name", "@each-type", "@error-msg", "@execute-dir", "@icon",
    "@installer-version", "@ioerr", "@language", "@makedir-help", "@pretend", "@special-msg",
    "@startup-help", "@user-level"
};

/** The words of (optional ...) and (delopts ...). */
static const char *const option_words[] = { "askuser", "fail", "force", "nofail", "oknodelete" };

/** Number of elements of an array. */
#define COUNT(a) ((int)(sizeof(a) / sizeof((a)[0])))

/** Kinds of items. */
enum {
    I_OPEN,     /**< '(' */
    I_CLOSE,    /**< ')', also a missing one that was added */
    I_STRING,   /**< a string, with its quotes */
    I_NUMBER,   /**< a number */
    I_SYMBOL    /**< any other word */
};

/** A part of the script. */
typedef struct Item {
    int type;       /**< I_ value */
    long start;     /**< offset of its first character */
    long end;       /**< offset after its last character */
    long line;      /**< its line, from 1 */
    long col;       /**< its column, from 1 */
    long next;      /**< the item after it and, for '(', after its clause */
    long parent;    /**< the '(' it is in, or -1 */
} Item;

/** @name What a name stands for */
/** @{ */
#define N_VARIABLE  1   /**< a variable that is set somewhere */
#define N_PROCEDURE 2   /**< a procedure */
#define N_REPORTED  4   /**< reported as never set */
/** @} */

/** A name used in the script. */
typedef struct Name {
    long item;      /**< the item it was found in first */
    int flags;      /**< N_ flags */
    long next;      /**< next name in the hash chain, or -1 */
} Name;

/** State of one analysis. */
typedef struct Parser {
    InstallerResult *res;   /**< the result being built */
    const char *s;          /**< the text */
    long len;               /**< its length */
    Item *items;            /**< the items */
    long item_count;        /**< their number */
    long item_cap;          /**< room for them */
    long symbol_cap;        /**< room for symbols */
    long diagnostic_cap;    /**< room for diagnostics */
    long token_cap;         /**< room for tokens */
    Name *names;            /**< the names */
    long name_count;        /**< their number */
    long name_cap;          /**< room for them */
    long buckets[NAME_BUCKETS]; /**< first name of each hash chain, or -1 */
    int dynamic;            /**< the script makes names of variables with symbolset */
    int open_string;        /**< a string was not closed: what follows it is guessed */
    int quiet;              /**< report() does nothing */
} Parser;

/**
 * @brief Fold a character to lower case (ASCII and Latin-1 letters).
 * @param c The character.
 * @return Its lower case form.
 */
static unsigned char fold(char c)
{
    unsigned char u = (unsigned char)c;
    if ((u >= 'A' && u <= 'Z') || (u >= 0xC0 && u <= 0xDE && u != 0xD7)) return (unsigned char)(u + 32);
    return u;
}

/**
 * @brief Compare a piece of the text with a word, without regard to case.
 * @param text The piece.
 * @param length Its length.
 * @param word The word, in lower case.
 * @return Less than, equal to or greater than 0, as strcmp().
 */
static int compare(const char *text, long length, const char *word)
{
    long i;
    for (i = 0; i < length; i++) {
        int d = (int)fold(text[i]) - (int)(unsigned char)word[i];
        if (d != 0 || word[i] == '\0') return d;
    }
    return word[length] == '\0' ? 0 : -1;
}

/**
 * @brief Make room for one more element of a growing array.
 * @param P The parser (out_of_memory is set on failure).
 * @param array The array.
 * @param count Its number of elements.
 * @param cap Its room (updated).
 * @param size Size of an element.
 * @return Non-zero if there is room.
 */
static int grow(Parser *P, void **array, long count, long *cap, size_t size)
{
    void *bigger;
    long n;
    if (count < *cap) return 1;
    n = *cap ? *cap * 2 : 32;
    bigger = realloc(*array, (size_t)n * size);
    if (!bigger) {
        P->res->out_of_memory = 1;
        return 0;
    }
    *array = bigger;
    *cap = n;
    return 1;
}

/**
 * @brief Get the range of an item; a string may end on another line.
 * @param P The parser.
 * @param it The item.
 * @return Its range.
 */
static InstallerRange range_of(const Parser *P, const Item *it)
{
    InstallerRange r;
    long i;
    r.start_line = r.end_line = it->line;
    r.start_col = r.end_col = it->col;
    for (i = it->start; i < it->end; i++) {
        r.end_col++;
        if (P->s[i] == '\n') {
            r.end_line++;
            r.end_col = 1;
        }
    }
    return r;
}

/**
 * @brief Add a diagnostic.
 * @param P The parser.
 * @param severity SCOUT_SEVERITY_ value.
 * @param at The item it is about.
 * @param before The text before the name.
 * @param name An item to name in the message, or NULL for none.
 * @param after The text after the name.
 * @param word A word after that text, or NULL for none; the message then ends with a quote.
 */
static void report(Parser *P, int severity, const Item *at, const char *before, const Item *name,
                   const char *after, const char *word)
{
    InstallerResult *r = P->res;
    size_t lb = strlen(before), la = strlen(after), lw = word ? strlen(word) : 0;
    size_t ln = name ? (size_t)(name->end - name->start) : 0;
    InstallerDiagnostic *d;
    char *text;
    if (P->quiet) return;
    if (!grow(P, (void **)&r->diagnostics, r->diagnostic_count, &P->diagnostic_cap, sizeof(InstallerDiagnostic))) return;
    text = (char *)malloc(lb + ln + la + lw + 2);
    if (!text) {
        r->out_of_memory = 1;
        return;
    }
    memcpy(text, before, lb);
    if (ln) memcpy(text + lb, P->s + name->start, ln);
    memcpy(text + lb + ln, after, la);
    if (word) {
        memcpy(text + lb + ln + la, word, lw);
        text[lb + ln + la + lw++] = '\'';
    }
    text[lb + ln + la + lw] = '\0';
    d = &r->diagnostics[r->diagnostic_count++];
    d->message = text;
    d->severity = severity;
    d->range = range_of(P, at);
}

/**
 * @brief Add a highlighting token.
 * @param P The parser.
 * @param it The item.
 * @param kind SCOUT_TOKEN_ value.
 */
static void add_token(Parser *P, const Item *it, int kind)
{
    InstallerResult *r = P->res;
    long *t;
    if (!grow(P, (void **)&r->tokens, r->token_count, &P->token_cap, 4 * sizeof(long))) return;
    t = r->tokens + r->token_count++ * 4;
    t[0] = it->line;
    t[1] = it->col;
    t[2] = it->end - it->start;
    t[3] = kind;
}

/* ------------------------------------------------------------ the words --- */

/**
 * @brief Find a command.
 * @param P The parser.
 * @param it The item.
 * @return The command, or NULL if it is none.
 */
static const Command *find_command(const Parser *P, const Item *it)
{
    int low = 0, high = COUNT(commands) - 1;
    if (it->type != I_SYMBOL) return NULL;
    while (low <= high) {
        int mid = (low + high) / 2, d = compare(P->s + it->start, it->end - it->start, commands[mid].name);
        if (d == 0) return &commands[mid];
        if (d < 0) high = mid - 1;
        else low = mid + 1;
    }
    return NULL;
}

/**
 * @brief Find a parameter.
 * @param P The parser.
 * @param it The item.
 * @return The parameter, or NULL if it is none.
 */
static const Param *find_param(const Parser *P, const Item *it)
{
    int low = 0, high = COUNT(params) - 1;
    if (it->type != I_SYMBOL) return NULL;
    while (low <= high) {
        int mid = (low + high) / 2, d = compare(P->s + it->start, it->end - it->start, params[mid].name);
        if (d == 0) return &params[mid];
        if (d < 0) high = mid - 1;
        else low = mid + 1;
    }
    return NULL;
}

/**
 * @brief Tell whether an item is one of the Installer's own variables.
 * @param P The parser.
 * @param it The item.
 * @return Non-zero if it is.
 */
static int is_system_variable(const Parser *P, const Item *it)
{
    int i;
    for (i = 0; i < COUNT(system_variables); i++)
        if (compare(P->s + it->start, it->end - it->start, system_variables[i]) == 0) return 1;
    return 0;
}

/**
 * @brief Tell whether a list of words, each followed by a space, has a word.
 * @param list The list, or NULL.
 * @param word The word.
 * @return Non-zero if it has.
 */
static int has_word(const char *list, const char *word)
{
    size_t length = strlen(word);
    while (list && *list) {
        const char *end = strchr(list, ' ');
        if ((size_t)(end - list) == length && memcmp(list, word, length) == 0) return 1;
        list = end + 1;
    }
    return 0;
}

const char *installer_parser_word(int list, int index)
{
    int i;
    if (list == 2) return index < COUNT(params) ? params[index].name : NULL;
    for (i = 0; i < COUNT(commands); i++) {
        char c = commands[i].name[0];
        if (c < 'a' || c > 'z' || ((commands[i].flags & C_CONTROL) == 0) != (list == 1)) continue;
        if (index-- == 0) return commands[i].name;
    }
    return NULL;
}

/* ------------------------------------------------------------- the items --- */

/**
 * @brief Tell whether a character ends a symbol.
 * @param c The character.
 * @return Non-zero if it does.
 */
static int is_delimiter(char c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' || c == '\0'
           || c == '(' || c == ')' || c == ';' || c == '"' || c == '\'';
}

/**
 * @brief Tell whether a word is a number.
 * @param text The word.
 * @param length Its length, at least 1.
 * @return Non-zero if it is decimal, hexadecimal ('$') or binary ('%').
 */
static int is_number(const char *text, long length)
{
    long i = 0;
    char base = 'd';
    if (text[0] == '$' || text[0] == '%') {
        base = text[0];
        i = 1;
    } else if (text[0] == '-' || text[0] == '+') {
        i = 1;
    }
    if (i == length) return 0;
    for (; i < length; i++) {
        char c = (char)fold(text[i]);
        if (base == '%') {
            if (c != '0' && c != '1') return 0;
        } else if (!(c >= '0' && c <= '9') && !(base == '$' && c >= 'a' && c <= 'f')) {
            return 0;
        }
    }
    return 1;
}

/**
 * @brief Add an item.
 * @param P The parser.
 * @param type I_ value.
 * @param start Offset of its first character.
 * @param end Offset after its last character.
 * @param line Its line.
 * @param col Its column.
 * @param parent The '(' it is in, or -1.
 */
static void add_item(Parser *P, int type, long start, long end, long line, long col, long parent)
{
    Item *it;
    if (!grow(P, (void **)&P->items, P->item_count, &P->item_cap, sizeof(Item))) return;
    it = &P->items[P->item_count++];
    it->type = type;
    it->start = start;
    it->end = end;
    it->line = line;
    it->col = col;
    it->next = P->item_count;
    it->parent = parent;
}

/**
 * @brief Close a clause.
 * @param P The parser.
 * @param open Its '('.
 * @param start Offset of the ')', or of the place where it is missing.
 * @param end Offset after it, or the same.
 * @param line Its line.
 * @param col Its column.
 * @return The clause around it, or -1.
 */
static long close_clause(Parser *P, long open, long start, long end, long line, long col)
{
    long parent = P->items[open].parent;
    add_item(P, I_CLOSE, start, end, line, col, open);
    P->items[open].next = P->item_count;
    return parent;
}

/**
 * @brief Tell whether a line starts with a statement that starts in the first
 *        column of nearly every script, and hardly ever in a text.
 * @param P The parser.
 * @param start Offset of the line.
 * @return Non-zero if it does.
 */
static int is_statement_line(const Parser *P, long start)
{
    static const char *const words[] = { "set", "procedure", "copyfiles", "copylib", "makedir", "welcome", "message", "complete" };
    long end = start + 1;
    int i;
    if (start >= P->len || P->s[start] != '(') return 0;
    while (end < P->len && !is_delimiter(P->s[end])) end++;
    for (i = 0; i < COUNT(words); i++)
        if (compare(P->s + start + 1, end - start - 1, words[i]) == 0) return 1;
    return 0;
}

/**
 * @brief Read the script into items.
 *
 * With @p recover, a clause that starts in the first column ends all that
 * are open, the innermost one being reported. A string with such a line in
 * it (is_statement_line(), or any '(' if the string has no end at all) ends
 * at the end of its first line.
 *
 * @param P The parser; its items are replaced.
 * @param recover Whether the script is known to miss a ')' or a quote.
 * @return Non-zero if a clause or string was not closed and @p recover was 0:
 *         nothing was reported and the items are not complete.
 */
static int scan(Parser *P, int recover)
{
    const char *s = P->s;
    long i = 0, line = 1, line_start = 0, open = -1, count = 0, extra = -1, extra_line = 0, extra_col = 0;
    int recovered = 0, broken = 0;

    P->item_count = 0;
    while (i < P->len && !P->res->out_of_memory) {
        long start = i, col = i - line_start + 1, start_line = line;
        char c = s[i++];
        if (c == '\n') {
            line++;
            line_start = i;
            continue;
        }
        if (c == ';') {
            while (i < P->len && s[i] != '\n') i++;
            continue;
        }
        if (++count % STOP_INTERVAL == 0 && installer_parser_should_stop && installer_parser_should_stop()) {
            P->res->stopped = 1;
            return 0;
        }
        if (c == '(') {
            if (recover && col == 1 && open >= 0) {
                /* after a string without its end, its clause lacks the rest */
                if (!broken)
                    report(P, SCOUT_SEVERITY_ERROR, &P->items[open],
                           "'(' is not closed before the next clause in the first column", NULL, "", NULL);
                broken = 0;
                while (open >= 0 && !P->res->out_of_memory) open = close_clause(P, open, start, start, line, col);
                if (P->res->out_of_memory) break;
                recovered = 1;
            }
            add_item(P, I_OPEN, start, i, line, col, open);
            open = P->item_count - 1;
        } else if (c == ')') {
            if (open >= 0) {
                open = close_clause(P, open, start, i, line, col);
            } else if (!recovered && extra < 0) {
                extra = start;
                extra_line = line;
                extra_col = col;
            }
        } else if (c == '"' || c == '\'') {
            long first_end = -1;
            int suspect = 0;
            while (i < P->len && s[i] != c) {
                if (s[i] == '\\' && i + 1 < P->len) i++;
                if (s[i] == '\n') {
                    if (first_end < 0) first_end = i;
                    if (i + 1 < P->len && s[i + 1] == '(') suspect |= is_statement_line(P, i + 1) ? 2 : 1;
                    line++;
                    line_start = i + 1;
                }
                i++;
            }
            if ((i >= P->len || suspect > 1) && !recover) return 1;
            if (i < P->len && suspect < 2) {
                i++;
            } else {
                Item quote;
                quote.type = I_STRING;
                quote.start = start;
                quote.end = start + 1;
                quote.line = start_line;
                quote.col = col;
                quote.next = quote.parent = -1;
                report(P, SCOUT_SEVERITY_ERROR, &quote, "string is not closed", NULL, "", NULL);
                recovered = broken = P->open_string = 1;
                if (first_end >= 0) {
                    i = first_end;
                    line = start_line;
                    line_start = start - col + 1;
                }
            }
            add_item(P, I_STRING, start, i, start_line, col, open);
        } else if (!is_delimiter(c)) {
            while (i < P->len && !is_delimiter(s[i])) i++;
            add_item(P, is_number(s + start, i - start) ? I_NUMBER : I_SYMBOL, start, i, line, col, open);
        }
    }
    if (P->res->out_of_memory) return 0;
    if (open >= 0 && !recovered) {
        if (!recover) return 1;
        report(P, SCOUT_SEVERITY_ERROR, &P->items[open], "'(' is not closed", NULL, "", NULL);
    }
    while (open >= 0 && !P->res->out_of_memory) open = close_clause(P, open, P->len, P->len, line, P->len - line_start + 1);
    if (extra >= 0 && !P->res->out_of_memory) {
        Item paren;
        paren.type = I_CLOSE;
        paren.start = extra;
        paren.end = extra + 1;
        paren.line = extra_line;
        paren.col = extra_col;
        paren.next = paren.parent = -1;
        report(P, SCOUT_SEVERITY_ERROR, &paren, "')' without '('", NULL, "", NULL);
    }
    return 0;
}

/* ------------------------------------------------------------- the names --- */

/**
 * @brief Find a name, or add it.
 * @param P The parser.
 * @param item The item with it; of a string, the text in the quotes.
 * @param add Whether to add it if it is missing.
 * @return The name, or NULL if it is missing or memory ran out; valid until
 *         the next one is added.
 */
static Name *find_name(Parser *P, long item, int add)
{
    const Item *it = &P->items[item];
    long quote = it->type == I_STRING, length = it->end - it->start - 2 * quote, i;
    const char *text = P->s + it->start + quote;
    unsigned long hash = 0;
    Name *n;
    for (i = 0; i < length; i++) hash = hash * 31 + fold(text[i]);
    hash %= NAME_BUCKETS;
    for (i = P->buckets[hash]; i >= 0; i = P->names[i].next) {
        const Item *other = &P->items[P->names[i].item];
        long q = other->type == I_STRING, k;
        if (other->end - other->start - 2 * q != length) continue;
        for (k = 0; k < length && fold(P->s[other->start + q + k]) == fold(text[k]); k++) ;
        if (k == length) return &P->names[i];
    }
    if (!add || !grow(P, (void **)&P->names, P->name_count, &P->name_cap, sizeof(Name))) return NULL;
    n = &P->names[P->name_count];
    n->item = item;
    n->flags = 0;
    n->next = P->buckets[hash];
    P->buckets[hash] = P->name_count++;
    return n;
}

/**
 * @brief Copy a piece of the text as a terminated string.
 * @param P The parser (out_of_memory is set on failure).
 * @param start Offset of its first character.
 * @param end Offset after its last character.
 * @return The copy (allocated), or NULL.
 */
static char *copy_text(Parser *P, long start, long end)
{
    size_t length = (size_t)(end - start);
    char *text = (char *)malloc(length + 1);
    if (!text) {
        P->res->out_of_memory = 1;
        return NULL;
    }
    memcpy(text, P->s + start, length);
    text[length] = '\0';
    return text;
}

/**
 * @brief Add a symbol.
 * @param P The parser.
 * @param item The item with its name.
 * @param kind SCOUT_SYMBOL_ value.
 * @param clause The '(' of the procedure's clause, or -1 for a variable.
 * @param detail Offset of the start of its detail, or -1 for none.
 * @param detail_end Offset of its end.
 */
static void add_symbol(Parser *P, long item, int kind, long clause, long detail, long detail_end)
{
    InstallerResult *r = P->res;
    const Item *it = &P->items[item];
    long quote = it->type == I_STRING, i;
    InstallerSymbol *s;
    if (!grow(P, (void **)&r->symbols, r->symbol_count, &P->symbol_cap, sizeof(InstallerSymbol))) return;
    s = &r->symbols[r->symbol_count];
    memset(s, 0, sizeof(*s));
    s->name = copy_text(P, it->start + quote, it->end - quote);
    if (!s->name) return;
    r->symbol_count++;
    s->kind = kind;
    s->selection = s->range = range_of(P, it);
    if (clause >= 0) {
        const Item *open = &P->items[clause], *close = &P->items[open->next - 1];
        s->range.start_line = open->line;
        s->range.start_col = open->col;
        s->range.end_line = close->line;
        s->range.end_col = close->col + (close->end - close->start);
    }
    if (detail < 0 || detail_end - detail > DETAIL_MAX) return;
    for (i = detail; i < detail_end; i++)
        if (P->s[i] == '\n' || P->s[i] == ';') return;
    s->detail = copy_text(P, detail, detail_end);
}

/**
 * @brief Note a variable that is set; the first time it becomes a symbol.
 * @param P The parser.
 * @param item The item with its name.
 * @param value The item with its value, or -1.
 */
static void define_variable(Parser *P, long item, long value)
{
    Name *n = find_name(P, item, 1);
    const Item *it = &P->items[item];
    long quote = it->type == I_STRING;
    if (!n || (n->flags & N_VARIABLE)) return;
    n->flags |= N_VARIABLE;
    if (it->end - it->start <= 2 * quote || P->s[it->start + quote] == '@') return;
    if (value >= 0 && (P->items[value].type == I_STRING || P->items[value].type == I_NUMBER))
        add_symbol(P, item, SCOUT_SYMBOL_VARIABLE, -1, P->items[value].start, P->items[value].end);
    else
        add_symbol(P, item, SCOUT_SYMBOL_VARIABLE, -1, -1, 0);
}

/**
 * @brief Collect the procedures and variables.
 * @param P The parser.
 */
static void collect(Parser *P)
{
    long i;
    for (i = 0; i + 1 < P->item_count && !P->res->out_of_memory; i++) {
        const Command *c;
        long k, end;
        if (P->items[i].type != I_OPEN) continue;
        c = find_command(P, &P->items[i + 1]);
        if (!c) continue;
        k = i + 2;
        end = P->items[i].next - 1;     /* its ')' */
        if (strcmp(c->name, "set") == 0 || strcmp(c->name, "symbolset") == 0) {
            int literal = c->name[1] == 'e';
            while (k < end) {
                long value = P->items[k].next;
                if (P->items[k].type == (literal ? I_SYMBOL : I_STRING)) define_variable(P, k, value < end ? value : -1);
                else if (!literal) P->dynamic = 1;
                k = value < end ? P->items[value].next : end;
            }
        } else if (strcmp(c->name, "procedure") == 0 && k < end && P->items[k].type == I_SYMBOL) {
            Name *n = find_name(P, k, 1);
            long last = k, arg;
            if (!n) return;
            if (n->flags & N_PROCEDURE)
                report(P, SCOUT_SEVERITY_WARNING, &P->items[k], "procedure '", &P->items[k], "' is defined twice", NULL);
            n->flags |= N_PROCEDURE;
            for (arg = k + 1; arg < end && P->items[arg].type == I_SYMBOL; arg++) last = arg;
            add_symbol(P, k, SCOUT_SYMBOL_PROCEDURE, i, P->items[k].start, P->items[last].end);
            for (arg = k + 1; arg <= last; arg++) define_variable(P, arg, -1);
        }
    }
}

/* ------------------------------------------------------------ the checks --- */

/**
 * @brief Tell whether an item is a clause with a parameter.
 * @param P The parser.
 * @param item The item.
 * @return The parameter, or NULL if it is something else.
 */
static const Param *param_clause(const Parser *P, long item)
{
    return P->items[item].type == I_OPEN ? find_param(P, &P->items[item + 1]) : NULL;
}

/**
 * @brief Check the number of arguments.
 * @param P The parser.
 * @param head The item with the name.
 * @param count The number of arguments.
 * @param min The fewest allowed.
 * @param max The most allowed.
 */
static void check_count(Parser *P, const Item *head, long count, int min, int max)
{
    if (count < min) report(P, SCOUT_SEVERITY_ERROR, head, "too few arguments for '", head, "'", NULL);
    else if (max != ANY && count > max) report(P, SCOUT_SEVERITY_WARNING, head, "too many arguments for '", head, "'", NULL);
}

/**
 * @brief Check a parameter: its place, its arguments and its option words.
 * @param P The parser.
 * @param open The '(' of its clause.
 * @param p The parameter.
 */
static void check_param(Parser *P, long open, const Param *p)
{
    const Item *head = &P->items[open + 1];
    long parent = P->items[open].parent, end = P->items[open].next - 1, k, count = 0;
    const Command *c = parent >= 0 ? find_command(P, &P->items[parent + 1]) : NULL;

    add_token(P, head, SCOUT_TOKEN_TYPE);
    if (!p->anywhere) {
        if (!c || !c->params) report(P, SCOUT_SEVERITY_WARNING, head, "parameter '", head, "' outside of a statement", NULL);
        else if (!has_word(c->params, p->name)) report(P, SCOUT_SEVERITY_WARNING, head, "'", head, "' is not a parameter of '", c->name);
    }
    for (k = open + 2; k < end; k = P->items[k].next) {
        const Item *it = &P->items[k];
        count++;
        if (it->type == I_STRING && (strcmp(p->name, "optional") == 0 || strcmp(p->name, "delopts") == 0)) {
            int i;
            for (i = 0; i < COUNT(option_words); i++)
                if (compare(P->s + it->start + 1, it->end - it->start - 2, option_words[i]) == 0) break;
            if (i == COUNT(option_words)) report(P, SCOUT_SEVERITY_WARNING, it, "unknown option ", it, "", NULL);
        }
    }
    check_count(P, head, count, p->min_args, p->max_args);
}

/**
 * @brief Report a parameter a command cannot do without.
 * @param P The parser.
 * @param head The item with the command.
 * @param missing Whether it is needed and missing.
 * @param name Its name.
 */
static void need(Parser *P, const Item *head, int missing, const char *name)
{
    if (missing) report(P, SCOUT_SEVERITY_WARNING, head, "'", head, "' needs the parameter '", name);
}

/**
 * @brief Check a command: its arguments and parameters.
 * @param P The parser.
 * @param open The '(' of its clause.
 * @param c The command.
 */
static void check_command(Parser *P, long open, const Command *c)
{
    const Item *head = &P->items[open + 1];
    long end = P->items[open].next - 1, k, count = 0;
    int found = 0, what = 0;

    if (c->flags & C_V44)
        report(P, SCOUT_SEVERITY_INFO, head, "'", head, "' is not known to the Installer of AmigaOS 3.2", NULL);
    for (k = open + 2; k < end; k = P->items[k].next) {
        const Param *p = param_clause(P, k);
        if (!p) {
            count++;
            continue;
        }
        if (strcmp(p->name, "prompt") == 0) found |= C_PROMPT;
        else if (strcmp(p->name, "source") == 0) found |= C_SOURCE;
        else if (strcmp(p->name, "dest") == 0) found |= C_DEST;
        else if (strcmp(p->name, "choices") == 0) found |= C_CHOICES;
        if (strcmp(p->name, "choices") == 0 || strcmp(p->name, "all") == 0 || strcmp(p->name, "pattern") == 0) what++;
    }
    check_count(P, head, count, c->min_args, c->max_args);
    if (strcmp(c->name, "set") == 0 || strcmp(c->name, "symbolset") == 0) {
        if (count >= 2 && count % 2) report(P, SCOUT_SEVERITY_ERROR, head, "'", head, "' has a name without a value", NULL);
    }
    found = c->flags & ~found;
    need(P, head, found & C_PROMPT, "prompt");
    need(P, head, found & C_CHOICES, "choices");
    need(P, head, found & C_SOURCE, "source");
    need(P, head, found & C_DEST, "dest");
    if (what > 1 && strcmp(c->name, "copyfiles") == 0)
        report(P, SCOUT_SEVERITY_WARNING, head, "only one of 'choices', 'all' and 'pattern' can be used", NULL, "", NULL);
}

/**
 * @brief Check a format string (RawDoFmt()) and the number of its arguments.
 * @param P The parser.
 * @param open The '(' of its clause.
 */
static void check_format(Parser *P, long open)
{
    const Item *head = &P->items[open + 1];
    long end = P->items[open].next - 1, k, count = 0, wanted = 0, i;
    int word = 0;
    for (k = open + 2; k < end; k = P->items[k].next) count++;
    for (i = head->start + 1; i < head->end - 1; i++) {
        int is_long = 0;
        if (P->s[i] != '%') continue;
        if (P->s[++i] == '%') continue;
        while (i < head->end - 1 && (P->s[i] == '-' || P->s[i] == '.' || (P->s[i] >= '0' && P->s[i] <= '9'))) i++;
        if (P->s[i] == 'l') {
            is_long = 1;
            i++;
        }
        if (P->s[i] == '\0' || !strchr("dDuUxXcsb", P->s[i])) continue;
        wanted++;
        if (!is_long && P->s[i] != 's' && P->s[i] != 'b') word = 1;
    }
    if (word) report(P, SCOUT_SEVERITY_WARNING, head, "numbers need 'l' in a format string, as in %ld", NULL, "", NULL);
    if (wanted > count) report(P, SCOUT_SEVERITY_WARNING, head, "too few arguments for the format string", NULL, "", NULL);
}

/**
 * @brief Check the start of a clause and what depends on it.
 * @param P The parser.
 * @param open Its '('.
 */
static void check_clause(Parser *P, long open)
{
    const Item *head = &P->items[open + 1];
    const Command *c;
    const Param *p;
    const Name *n;

    switch (head->type) {
    case I_CLOSE:
        if (head->end > head->start) report(P, SCOUT_SEVERITY_ERROR, &P->items[open], "empty clause", NULL, "", NULL);
        return;
    case I_NUMBER:
        report(P, SCOUT_SEVERITY_ERROR, head, "a clause cannot start with a number", NULL, "", NULL);
        return;
    case I_STRING:
        check_format(P, open);
        return;
    case I_SYMBOL:
        break;
    default:
        return;
    }
    if ((c = find_command(P, head)) != NULL) {
        check_command(P, open, c);
    } else if ((p = find_param(P, head)) != NULL) {
        check_param(P, open, p);
    } else if ((n = find_name(P, open + 1, 0)) != NULL && (n->flags & N_PROCEDURE)) {
        add_token(P, head, SCOUT_TOKEN_FUNCTION);
    } else if (is_system_variable(P, head)) {
        add_token(P, head, SCOUT_TOKEN_CONSTANT);
    } else if (!n || !(n->flags & N_VARIABLE)) {
        report(P, SCOUT_SEVERITY_WARNING, head, "unknown command or procedure '", head, "'", NULL);
    }
}

/**
 * @brief Check a symbol that is not at the start of a clause.
 * @param P The parser.
 * @param item The symbol.
 */
static void check_symbol(Parser *P, long item)
{
    const Item *it = &P->items[item];
    const char *text = P->s + it->start;
    long length = it->end - it->start;
    Name *n;

    if (compare(text, length, "true") == 0 || compare(text, length, "false") == 0) return;
    if (is_system_variable(P, it)) {
        add_token(P, it, SCOUT_TOKEN_CONSTANT);
        return;
    }
    if (find_command(P, it) || find_param(P, it)) {
        report(P, SCOUT_SEVERITY_ERROR, it, "the name '", it, "' is reserved and cannot be used as a value", NULL);
        return;
    }
    n = find_name(P, item, 0);
    if (n && (n->flags & N_PROCEDURE)) {
        add_token(P, it, SCOUT_TOKEN_FUNCTION);
        return;
    }
    if (text[0] == '@' && !(n && (n->flags & N_VARIABLE))) {
        report(P, SCOUT_SEVERITY_WARNING, it, "the Installer has no variable '", it, "'", NULL);
        return;
    }
    if (P->dynamic || (n && (n->flags & (N_VARIABLE | N_REPORTED)))) return;
    n = find_name(P, item, 1);
    if (!n) return;
    n->flags |= N_REPORTED;
    report(P, SCOUT_SEVERITY_WARNING, it, "variable '", it, "' is never set", NULL);
}

/**
 * @brief Make the checks and the tokens.
 * @param P The parser.
 */
static void check(Parser *P)
{
    long i;
    for (i = 0; i < P->item_count && !P->res->out_of_memory; i++) {
        const Item *it = &P->items[i];
        if (i % STOP_INTERVAL == 0 && installer_parser_should_stop && installer_parser_should_stop()) {
            P->res->stopped = 1;
            return;
        }
        if (it->type == I_OPEN) check_clause(P, i);
        else if (it->type == I_SYMBOL && (it->parent < 0 || it->parent != i - 1)) check_symbol(P, i);
    }
}

/**
 * @brief Compare two diagnostics by their place, for qsort().
 * @param a The one.
 * @param b The other.
 * @return Less than, equal to or greater than 0.
 */
static int by_place(const void *a, const void *b)
{
    const InstallerRange *x = &((const InstallerDiagnostic *)a)->range, *y = &((const InstallerDiagnostic *)b)->range;
    if (x->start_line != y->start_line) return x->start_line < y->start_line ? -1 : 1;
    return x->start_col < y->start_col ? -1 : x->start_col > y->start_col;
}

InstallerResult *installer_parser_analyze(const char *source, size_t length)
{
    InstallerResult *res = (InstallerResult *)calloc(1, sizeof(InstallerResult));
    Parser *P;
    long i;
    if (!res) return NULL;
    P = (Parser *)calloc(1, sizeof(Parser));
    if (!P) {
        free(res);
        return NULL;
    }
    P->res = res;
    P->s = source;
    P->len = (long)length;
    for (i = 0; i < NAME_BUCKETS; i++) P->buckets[i] = -1;
    if (scan(P, 0)) scan(P, 1);
    if (!res->out_of_memory && !res->stopped) collect(P);
    P->quiet = P->open_string;      /* the rest would only be errors that follow from it */
    if (!res->out_of_memory && !res->stopped) check(P);
    if (res->diagnostic_count > 1)
        qsort(res->diagnostics, (size_t)res->diagnostic_count, sizeof(InstallerDiagnostic), by_place);
    free(P->items);
    free(P->names);
    free(P);
    return res;
}

void installer_result_free(InstallerResult *res)
{
    long i;
    if (!res) return;
    for (i = 0; i < res->symbol_count; i++) {
        free(res->symbols[i].name);
        free(res->symbols[i].detail);
    }
    for (i = 0; i < res->diagnostic_count; i++) free(res->diagnostics[i].message);
    free(res->symbols);
    free(res->diagnostics);
    free(res->tokens);
    free(res);
}

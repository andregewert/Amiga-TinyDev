/**
 * @file installer_parser.h
 * @brief Interface of the Installer parser of Scout: the check of one script
 *        of the Amiga Installer, its procedures and variables as symbols,
 *        its parameters as highlighting tokens, and the handling of the
 *        requests of the Scout protocol.
 *
 * Portable C without Amiga headers, so the host tests can use it.
 */
#ifndef TINYDEV_INSTALLER_PARSER_H
#define TINYDEV_INSTALLER_PARSER_H

#include <stddef.h>
#include "json.h"
#include "scout_protocol.h"

#ifdef __cplusplus
extern "C" {
#endif

/** A range in the file (1-based lines and byte columns, end exclusive). */
typedef struct InstallerRange {
    long start_line;    /**< first line */
    long start_col;     /**< first column */
    long end_line;      /**< line of the end */
    long end_col;       /**< column after the last character */
} InstallerRange;

/** A procedure or variable of the script, as a symbol. */
typedef struct InstallerSymbol {
    char *name;         /**< its name (allocated) */
    char *detail;       /**< how a procedure is called, or a variable's first value if it is a literal, or NULL (allocated) */
    int kind;           /**< SCOUT_SYMBOL_PROCEDURE or SCOUT_SYMBOL_VARIABLE */
    InstallerRange range;   /**< the clause of the procedure, or the variable's name */
    InstallerRange selection; /**< the name */
} InstallerSymbol;

/** A problem found in the file. */
typedef struct InstallerDiagnostic {
    char *message;      /**< one line of text (allocated) */
    int severity;       /**< SCOUT_SEVERITY_ value */
    InstallerRange range;   /**< where it is */
} InstallerDiagnostic;

/** The result of checking a file. */
typedef struct InstallerResult {
    InstallerSymbol *symbols;           /**< the procedures and variables, in the order of the file */
    long symbol_count;              /**< number of symbols */
    InstallerDiagnostic *diagnostics;   /**< the diagnostics, in the order of the file */
    long diagnostic_count;          /**< number of diagnostics */
    long *tokens;                   /**< highlighting tokens, four values each: line, column, length, SCOUT_TOKEN_ kind */
    long token_count;               /**< number of tokens (values / 4) */
    int out_of_memory;              /**< memory ran out; the result is incomplete */
    int stopped;                    /**< installer_parser_should_stop() asked to stop; the result is incomplete */
} InstallerResult;

/**
 * @brief Optional function the analysis calls now and then; when it
 *        returns non-zero, the analysis stops (InstallerResult::stopped).
 *
 * The program sets it to a Ctrl-C check; NULL (the default) never stops.
 */
extern int (*installer_parser_should_stop)(void);

/**
 * @brief Check an Installer script.
 *
 * The language is that of the Installer 47 of AmigaOS 3.2, with what only
 * the Installer 44 of AmigaOS 3.5 and 3.9 has (trace, retrace, back). All
 * names are compared without regard to case. The script is read into a flat
 * tree of clauses; the definitions are collected first, so a procedure may
 * be used before its place in the file.
 *
 * Errors: a parenthesis or string not closed; a closing parenthesis too
 * many; an empty clause; a number at the start of a clause; the name of a
 * command or parameter where a value belongs; too few arguments; "set" with
 * a name without a value. Warnings: an unknown command or procedure; a
 * variable that is never set (once per name; not if the script makes names
 * with "symbolset"); too many arguments; a parameter the statement does
 * not have, or outside of a statement; a missing parameter (prompt,
 * choices, source, dest); "choices", "all" and "pattern" together; an
 * unknown word in "optional"; a format string with "%d" for "%ld" or with
 * too few arguments; a procedure defined twice. Information: a command
 * that the Installer 47 does not know.
 *
 * When parentheses are missing at the end of the script, the place is
 * guessed: a clause starting in the first column while another one is open
 * ends that one, which is reported and closed, so the rest is still checked.
 * A string that goes on over such a clause is taken as not closed; then only
 * such errors are reported.
 *
 * Symbols: every procedure, and every variable at its first "set" (also
 * with a literal name in "symbolset") if its name does not start with '\@'.
 *
 * Tokens: names of parameters as SCOUT_TOKEN_TYPE where they start a clause,
 * names of procedures as SCOUT_TOKEN_FUNCTION, the Installer's own variables
 * (\@...) as SCOUT_TOKEN_CONSTANT. The commands are words of the lexical rules.
 *
 * @param source The text (any bytes; need not be terminated).
 * @param length Its length.
 * @return The result (free it with installer_result_free()), or NULL if out of
 *         memory.
 */
InstallerResult *installer_parser_analyze(const char *source, size_t length);

/**
 * @brief Free a result.
 * @param res The result (may be NULL).
 */
void installer_result_free(InstallerResult *res);

/** @name Word lists of the lexical rules */
/** @{ */
/**
 * @brief Get a word of the language.
 * @param list 0: control words, 1: other commands, 2: parameters.
 * @param index The number of the word in its list, from 0.
 * @return The word, or NULL after the last one.
 */
const char *installer_parser_word(int list, int index);
/** @} */

/**
 * @brief Write the result of scout/describe.
 * @param w The writer.
 */
void installer_parser_describe(JsonWriter *w);

/**
 * @brief Answer one request of the Scout protocol.
 *
 * Knows scout/describe and scout/analyze; other methods are answered with
 * the "unknown method" error.
 *
 * @param request The request (one line of JSON).
 * @param response The writer of the answer (one line of JSON, without the
 *                 line end).
 * @return 1 if an answer was written (also an error answer); 0 if the
 *         analysis was stopped (installer_parser_should_stop()) and nothing
 *         was written.
 */
int installer_parser_handle_request(const char *request, JsonWriter *response);

#ifdef __cplusplus
}
#endif

#endif /* TINYDEV_INSTALLER_PARSER_H */

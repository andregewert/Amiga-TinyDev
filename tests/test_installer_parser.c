/**
 * @file test_installer_parser.c
 * @brief Host-native tests of the Installer parser: the checks, the
 *       procedures and variables as symbols, the tokens and the Scout
 *        protocol, with the sample in tests/data/installer_parser/.
 */
#include "installer_parser.h"
#include "scout_rpc.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/** Directory of the samples (tests run from the project root). */
#define DATA "tests/data/installer_parser/"

/** Number of checks made. */
static int g_test_count = 0;
/** Number of checks that failed. */
static int g_fail_count = 0;

/** Check a condition; on failure print its line and text. */
#define TEST_ASSERT(cond) do { \
        g_test_count++; \
        if (!(cond)) { \
            g_fail_count++; \
            printf("%s:%d: failed: %s\n", __FILE__, __LINE__, #cond); \
        } \
    } while (0)

/**
 * @brief Read a whole file.
 * @param path The file.
 * @param[out] length Its length.
 * @return Its contents (free() it), or NULL.
 */
static char *read_all(const char *path, size_t *length)
{
    FILE *f = fopen(path, "rb");
    char *buf;
    long size;
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    fseek(f, 0, SEEK_SET);
    buf = (char *)malloc((size_t)size + 1);
    if (buf) *length = fread(buf, 1, (size_t)size, f);
    fclose(f);
    return buf;
}

/**
 * @brief Check a text for exactly one diagnostic.
 * @param text The text.
 * @param severity The severity it must have.
 * @param line The line it must be in.
 * @param col The column it must start in.
 * @param message A part of its message.
 * @return Non-zero if the text has just that diagnostic.
 */
static int only(const char *text, int severity, long line, long col, const char *message)
{
    InstallerResult *r = installer_parser_analyze(text, strlen(text));
    int ok = r && r->diagnostic_count == 1 && r->diagnostics[0].severity == severity
             && r->diagnostics[0].range.start_line == line && r->diagnostics[0].range.start_col == col
             && strstr(r->diagnostics[0].message, message) != NULL;
    if (r && !ok) {
        long i;
        for (i = 0; i < r->diagnostic_count; i++)
            printf("  got %ld:%ld: %s\n", r->diagnostics[i].range.start_line, r->diagnostics[i].range.start_col,
                   r->diagnostics[i].message);
    }
    installer_result_free(r);
    return ok;
}

/**
 * @brief Count the diagnostics of a text.
 * @param text The text.
 * @return Their number.
 */
static long count(const char *text)
{
    InstallerResult *r = installer_parser_analyze(text, strlen(text));
    long n = r ? r->diagnostic_count : -1;
    installer_result_free(r);
    return n;
}

/**
 * @brief Tell whether a result has a token.
 * @param r The result.
 * @param line Its line.
 * @param col Its column.
 * @param length Its length.
 * @param kind Its kind.
 * @return Non-zero if it is there.
 */
static int has_token(const InstallerResult *r, long line, long col, long length, int kind)
{
    long i;
    for (i = 0; i < r->token_count; i++) {
        const long *t = r->tokens + i * 4;
        if (t[0] == line && t[1] == col && t[2] == length && t[3] == kind) return 1;
    }
    return 0;
}

/** @brief The sample has no problems; its symbols and tokens. */
static void test_sample(void)
{
    static const char *const names[] = { "#l", "#count", "#text", "P_COPY", "#file", "#where", "#parts", "dynamic" };
    size_t length = 0;
    char *text = read_all(DATA "Install", &length);
    InstallerResult *r;
    long i;
    TEST_ASSERT(text != NULL);
    if (!text) return;
    r = installer_parser_analyze(text, length);
    TEST_ASSERT(r != NULL);
    if (r) {
        TEST_ASSERT(r->diagnostic_count == 0);
        for (i = 0; i < r->diagnostic_count; i++)
            printf("  sample %ld: %s\n", r->diagnostics[i].range.start_line, r->diagnostics[i].message);
        TEST_ASSERT(r->symbol_count == 8);
        for (i = 0; i < r->symbol_count && i < 8; i++) TEST_ASSERT(strcmp(r->symbols[i].name, names[i]) == 0);
        if (r->symbol_count == 8) {
            const InstallerSymbol *p = &r->symbols[3];
            TEST_ASSERT(p->kind == SCOUT_SYMBOL_PROCEDURE && r->symbols[4].kind == SCOUT_SYMBOL_VARIABLE);
            TEST_ASSERT(p->detail && strcmp(p->detail, "P_COPY #file #where") == 0);
            TEST_ASSERT(p->range.start_line == 7 && p->range.start_col == 1);
            TEST_ASSERT(p->range.end_line == 15 && p->range.end_col == 12);
            TEST_ASSERT(p->selection.start_line == 7 && p->selection.start_col == 12 && p->selection.end_col == 18);
            TEST_ASSERT(r->symbols[0].detail == NULL);
            TEST_ASSERT(r->symbols[1].detail && strcmp(r->symbols[1].detail, "5") == 0);
        }
        TEST_ASSERT(has_token(r, 2, 16, 9, SCOUT_TOKEN_CONSTANT));     /* @language */
        TEST_ASSERT(has_token(r, 8, 24, 5, SCOUT_TOKEN_TYPE));         /* noreq */
        TEST_ASSERT(has_token(r, 20, 2, 6, SCOUT_TOKEN_FUNCTION));     /* the call of P_COPY */
        installer_result_free(r);
    }
    free(text);
}

/** @brief Parentheses and strings that are not closed, and how the rest is checked. */
static void test_structure(void)
{
    InstallerResult *r;
    static const char missing[] = "(set a 1)\n(if a\n  (message \"x\")\n(set b 2)\n(nope)\n";
    static const char quote[] = "(set a \"x)\n(set b \"y\")\n(procedure P (message a))\n(nope)\n";

    TEST_ASSERT(count("") == 0);
    TEST_ASSERT(count("; only a comment (") == 0);
    TEST_ASSERT(only("(message \"x\"", 1, 1, 1, "'(' is not closed"));
    TEST_ASSERT(only("(message \"x\"))", 1, 1, 14, "')' without '('"));
    TEST_ASSERT(only("(message \"x)\n", 1, 1, 10, "string is not closed"));
    TEST_ASSERT(only("()", 1, 1, 1, "empty clause"));
    TEST_ASSERT(only("(5 6)", 1, 1, 2, "cannot start with a number"));
    TEST_ASSERT(count("(message \"a\\\"b\" 'c\"d' \"(C) text\n(like this)\")") == 0);

    r = installer_parser_analyze(missing, sizeof(missing) - 1);
    TEST_ASSERT(r && r->diagnostic_count == 2 && r->symbol_count == 2);
    if (r && r->diagnostic_count == 2) {
        TEST_ASSERT(r->diagnostics[0].range.start_line == 2 && strstr(r->diagnostics[0].message, "not closed before"));
        TEST_ASSERT(r->diagnostics[1].range.start_line == 5 && strstr(r->diagnostics[1].message, "unknown command"));
    }
    installer_result_free(r);
    r = installer_parser_analyze(quote, sizeof(quote) - 1);
    TEST_ASSERT(r && r->diagnostic_count == 1 && r->symbol_count == 3);
    if (r && r->diagnostic_count == 1) TEST_ASSERT(r->diagnostics[0].range.start_line == 1 && r->diagnostics[0].range.start_col == 8);
    installer_result_free(r);
}

/** @brief Arguments, parameters and format strings of the commands. */
static void test_commands(void)
{
    static const char *const known[] = { "set", "if", "copylib", "xor", "abort", "working", "delopts", "all", "swapcolors" };
    size_t i;
    int list, k, total = 0;

    TEST_ASSERT(only("(tackon \"a\")", 1, 1, 2, "too few arguments for 'tackon'"));
    TEST_ASSERT(only("(strlen \"a\" \"b\")", 2, 1, 2, "too many arguments for 'strlen'"));
    TEST_ASSERT(only("(if 1 (working) (working) (working))", 2, 1, 2, "too many arguments for 'if'"));
    TEST_ASSERT(only("(set a 1 b)", 1, 1, 2, "a name without a value"));
    TEST_ASSERT(only("(nope 1)", 2, 1, 2, "unknown command or procedure 'nope'"));
    TEST_ASSERT(only("(askdir (help \"h\"))", 2, 1, 2, "'askdir' needs the parameter 'prompt'"));
    TEST_ASSERT(only("(copylib (source \"a\"))", 2, 1, 2, "'copylib' needs the parameter 'dest'"));
    TEST_ASSERT(only("(copyfiles (source \"a\") (dest \"b\") (all) (pattern \"#?\"))", 2, 1, 2, "only one of"));
    TEST_ASSERT(only("(copylib (source \"a\") (dest \"b\") (all))", 2, 1, 35, "'all' is not a parameter of 'copylib'"));
    TEST_ASSERT(only("(prompt \"a\")", 2, 1, 2, "outside of a statement"));
    TEST_ASSERT(only("(delete \"a\" (optional \"forced\"))", 2, 1, 23, "unknown option"));
    TEST_ASSERT(only("(trace)", 3, 1, 2, "AmigaOS 3.2"));
    TEST_ASSERT(count("(MESSAGE (CAT \"a\" 1) (HELP \"b\"))(openwbobject \"SYS:\")(reboot)") == 0);
    TEST_ASSERT(count("(run \"x\" (back (exit)) (Confirm) (prompt \"p\") (help \"h\"))") == 0);

    TEST_ASSERT(only("(message (\"%d\" 1))", 2, 1, 11, "need 'l'"));
    TEST_ASSERT(only("(message (\"%s and %ld\" \"a\"))", 2, 1, 11, "too few arguments for the format string"));
    TEST_ASSERT(count("(message (\"100%% %-5.3ld %lx\" 1 2))") == 0);
    TEST_ASSERT(count("(set f \"%ld\")(message (f 1))") == 0);

    for (i = 0; i < sizeof(known) / sizeof(known[0]); i++) {
        int found = 0;
        for (list = 0; list < 3; list++)
            for (k = 0; installer_parser_word(list, k); k++) found += strcmp(installer_parser_word(list, k), known[i]) == 0;
        TEST_ASSERT(found == 1);
    }
    /* every word is found by the search in the sorted tables */
    for (list = 0; list < 3; list++)
        for (k = 0; installer_parser_word(list, k); k++) {
            char text[64];
            sprintf(text, "(message %s)", installer_parser_word(list, k));
            total++;
            if (!only(text, 1, 1, 10, "is reserved")) printf("  word %s\n", installer_parser_word(list, k));
            TEST_ASSERT(count(text) == 1);
        }
    TEST_ASSERT(total > 100);
}

/** @brief Variables and procedures. */
static void test_names(void)
{
    TEST_ASSERT(only("(message #a #A)", 2, 1, 10, "variable '#a' is never set"));
    TEST_ASSERT(count("(message #a)(set #A 1)") == 0);
    TEST_ASSERT(count("(message TRUE false -5 $ff %01 @user-level)") == 0);
    TEST_ASSERT(count("(symbolset (cat \"a\" 1) 5)(message a1)") == 0);
    TEST_ASSERT(count("(symbolset \"a1\" 5)(message a1)") == 0);
    TEST_ASSERT(only("(set files 1)", 1, 1, 6, "'files' is reserved"));
    TEST_ASSERT(only("(message @askbool-help)", 2, 1, 10, "the Installer has no variable '@askbool-help'"));
    TEST_ASSERT(count("(P 1)(procedure p x (message x))") == 0);
    TEST_ASSERT(only("(procedure P (working))(procedure p (working))", 2, 1, 35, "defined twice"));
}

/** What the test of stopping counts. */
static int g_asked;

/**
 * @brief Ask to stop.
 * @return 1.
 */
static int stop_now(void)
{
    g_asked++;
    return 1;
}

/** @brief The analysis stops when asked to. */
static void test_stop(void)
{
    InstallerResult *r;
    installer_parser_should_stop = stop_now;
    r = installer_parser_analyze("(working)", 9);
    TEST_ASSERT(r && r->stopped && g_asked == 1);
    installer_result_free(r);
    installer_parser_should_stop = NULL;
}

/** @brief The requests of the Scout protocol. */
static void test_rpc(void)
{
    JsonWriter out;
    JsonValue *v;
    const JsonValue *result, *lang;
    json_writer_init_alloc(&out, 256);

    TEST_ASSERT(installer_parser_handle_request("{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":\"scout/describe\"}", &out));
    v = json_parse(json_writer_get(&out), NULL);
    result = json_obj_get(v, "result");
    lang = json_array_get(json_obj_get_array(result, "languages"), 0);
    TEST_ASSERT(lang && strcmp(json_obj_get_string(lang, "id", ""), "installer") == 0);
    TEST_ASSERT(json_array_length(json_obj_get_array(lang, "extensions")) == 2);
    TEST_ASSERT(json_array_length(json_obj_get_array(json_obj_get(lang, "syntax"), "strings")) == 2);
    json_value_free(v);

    out.length = 0;
    TEST_ASSERT(installer_parser_handle_request("{\"jsonrpc\":\"2.0\",\"id\":2,\"method\":\"scout/analyze\","
                                            "\"params\":{\"path\":\"" DATA "Install\",\"want\":[\"diagnostics\"]}}",
                                            &out));
    v = json_parse(json_writer_get(&out), NULL);
    result = json_obj_get(v, "result");
    TEST_ASSERT(json_array_length(json_obj_get_array(result, "diagnostics")) == 0);
    TEST_ASSERT(json_obj_get(result, "tokens") == NULL && json_obj_get(result, "symbols") == NULL);
    json_value_free(v);

    out.length = 0;
    TEST_ASSERT(installer_parser_handle_request("{\"jsonrpc\":\"2.0\",\"id\":3,\"method\":\"scout/analyze\","
                                            "\"params\":{\"path\":\"" DATA "Install\"}}", &out));
    TEST_ASSERT(strstr(json_writer_get(&out), "\"tokens\":[2,16,9,4,") != NULL);
    v = json_parse(json_writer_get(&out), NULL);
    result = json_obj_get(v, "result");
    TEST_ASSERT(json_array_length(json_obj_get_array(result, "symbols")) == 8);
    TEST_ASSERT(json_obj_get_int(json_array_get(json_obj_get_array(result, "symbols"), 3), "kind", 0) == SCOUT_SYMBOL_PROCEDURE);
    json_value_free(v);

    out.length = 0;
    TEST_ASSERT(installer_parser_handle_request("{\"jsonrpc\":\"2.0\",\"id\":4,\"method\":\"scout/analyze\","
                                            "\"params\":{\"path\":\"x\",\"language\":\"c\"}}", &out));
    TEST_ASSERT(strstr(json_writer_get(&out), "\"error\"") != NULL);

    out.length = 0;
    TEST_ASSERT(installer_parser_handle_request("{\"jsonrpc\":\"2.0\",\"id\":5,\"method\":\"scout/analyze\","
                                            "\"params\":{\"path\":\"" DATA "missing\"}}", &out));
    TEST_ASSERT(strstr(json_writer_get(&out), "cannot read") != NULL);
    json_writer_free(&out);
}

/**
 * @brief Run the tests.
 * @return 0 if all passed, 1 otherwise.
 */
int main(void)
{
    test_sample();
    test_structure();
    test_commands();
    test_names();
    test_stop();
    test_rpc();
    printf("installer_parser: %d tests, %d failures\n", g_test_count, g_fail_count);
    return g_fail_count ? 1 : 0;
}

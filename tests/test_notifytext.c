/**
 * @file test_notifytext.c
 * @brief Host-native tests of the notifications' portable part.
 */
#include "notifytext.h"
#include "appprefs.h"

#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>

/** @brief Which runs are reported. */
static void test_wanted(void)
{
    assert(!notifytext_wanted(NOTIFY_NEVER, 0, 1, 100));
    assert(!notifytext_wanted(NOTIFY_ERRORS, 0, 0, 100));
    assert(notifytext_wanted(NOTIFY_ERRORS, 10, 1, 10));
    assert(!notifytext_wanted(NOTIFY_ERRORS, 10, 1, 9));
    assert(notifytext_wanted(NOTIFY_ALWAYS, 0, 0, 0));
    assert(!notifytext_wanted(NOTIFY_ALWAYS, 10, 0, 9));
}

/** @brief The commands for Herald. */
static void test_herald(void)
{
    char out[200];
    size_t n;
    assert(notifytext_herald_register(out, sizeof(out), "TinyDev", "Work:My Tools/TinyDev"));
    assert(strcmp(out, "REGISTERAPP APP=\"TinyDev\" ICON=\"Work:My Tools/TinyDev\"") == 0);
    assert(notifytext_herald_register(out, sizeof(out), "TinyDev", ""));
    assert(strcmp(out, "REGISTERAPP APP=\"TinyDev\"") == 0);
    assert(notifytext_herald_notify(out, sizeof(out), "TinyDev", "TINYDEV.1", "SHOW", 1,
                                    "The \"Boss\" *\n2", "Build \"x\" failed.\n1:02 min"));
    assert(strcmp(out, "NOTIFY APP=\"TinyDev\" PRI=5 TITLE=\"The *\"Boss*\" ** 2\" BACKRXMSG=\"SHOW\" "
                       "AREXXPORT=\"TINYDEV.1\" TEXT=Build \"x\" failed.\\n1:02 min") == 0);
    assert(notifytext_herald_notify(out, sizeof(out), "TinyDev", "", "SHOW", 0, "a", "b"));
    assert(strcmp(out, "NOTIFY APP=\"TinyDev\" PRI=3 TITLE=\"a\" TEXT=b") == 0);
    /* it fits with its terminator, not without */
    n = strlen(out);
    assert(notifytext_herald_notify(out, n + 1, "TinyDev", "", "", 0, "a", "b"));
    assert(!notifytext_herald_notify(out, n, "TinyDev", "", "", 0, "a", "b"));
}

/**
 * @brief Run the tests.
 * @return 0.
 */
int main(void)
{
    test_wanted();
    test_herald();
    puts("notification tests passed");
    return 0;
}

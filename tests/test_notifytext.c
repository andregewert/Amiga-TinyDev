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

/** @brief The script for a Pixoo. */
static void test_pixoo(void)
{
    PixooMessage m = { "PixooCtl", "192.168.1.50", "Work:My Tools/ok.iff", "HelloBench", 0x40FF40, 15,
                       PIXOO_CLOUD, "T:x.marker", "T:x.channel" };
    char out[3000];
    assert(notifytext_pixoo_width("", 0) == 0);
    assert(notifytext_pixoo_width("Mi N", 4) == 6 + 2 + 3 + 5 - 1);
    assert(notifytext_pixoo_script(out, sizeof(out), &m));
    assert(strcmp(out,
        "FailAt 21\n"
        "PixooCtl HOST=\"192.168.1.50\" FILL=000000 IMAGE=\"Work:My Tools/ok.iff\" TEXT=\"HelloBench\""
        " X=13 Y=52 COLOR=40FF40\n"
        "If WARN\nSkip end\nEndIf\n"
        "Wait 15\n"
        "If NOT EXISTS \"T:x.marker\"\nQuit\nEndIf\n"
        "PixooCtl HOST=\"192.168.1.50\" CHANNEL=1\n"
        "Lab end\n"
        "If EXISTS \"T:x.marker\"\nDelete >NIL: \"T:x.marker\" \"T:x.channel\" QUIET\nEndIf\n") == 0);

    m.after = PIXOO_PREVIOUS;
    m.command = "Work:My Tools/PixooCtl";
    m.text = "A `name` that is much too long for it";
    assert(notifytext_pixoo_script(out, sizeof(out), &m));
    assert(strstr(out, "If NOT EXISTS \"T:x.channel\"\n\"Work:My Tools/PixooCtl\" >\"T:x.channel\" HOST=\"192.168.1.50\""
                       " CMD={\"Command\":\"Channel/GetIndex\"}\nIf WARN\nSkip end\nEndIf\nEndIf\n") != NULL);
    assert(strstr(out, "Search >NIL: \"T:x.channel\" SEARCH=\"SelectIndex*\":3\" QUIET\nIf NOT WARN\n"
                       "\"Work:My Tools/PixooCtl\" HOST=\"192.168.1.50\" CHANNEL=3\nSkip end\nEndIf\n") != NULL);
    /* cut to 62 pixels: 4+3 +2+4+4+6+4+2 +3 +4*4 +3 +2+4 +3 = 60, no "m" */
    assert(strstr(out, "TEXT=\"A 'name' that is \" X=2 ") != NULL);

    /* it stays: nothing after the picture but the clean-up */
    m.after = PIXOO_STAY;
    m.text = "";
    assert(notifytext_pixoo_script(out, sizeof(out), &m));
    assert(strstr(out, "Wait") == NULL && strstr(out, "CHANNEL") == NULL && strstr(out, "TEXT=") == NULL);
    assert(!notifytext_pixoo_script(out, 100, &m));
}

/**
 * @brief Run the tests.
 * @return 0.
 */
int main(void)
{
    test_wanted();
    test_herald();
    test_pixoo();
    puts("notification tests passed");
    return 0;
}

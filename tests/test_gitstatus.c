/**
 * @file test_gitstatus.c
 * @brief Host-native tests of the reading of am-git's status.
 */
#include "gitstatus.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief The output of am-git 0.12.1 as seen on the Amiga, and git's forms.
 */
static void test_parse(void)
{
    GitStatus st;
    gitstatus_init(&st);
    /* am-git 0.12.1 (a file name with an ISO-8859-1 umlaut) */
    assert(gitstatus_parse(&st, "A  README.md\n M d\xF6ku.md\n?? test.md\n") == 1);
    assert(st.count == 3);
    assert(gitstatus_state(&st, "README.md", 0) == GIT_ST_STAGED);
    assert(gitstatus_state(&st, "D\xD6KU.md", 0) == GIT_ST_MODIFIED);   /* case ignored */
    assert(gitstatus_state(&st, "test.md", 0) == GIT_ST_UNTRACKED);
    assert(gitstatus_state(&st, "other.md", 0) == GIT_ST_CLEAN);
    assert(gitstatus_state(&st, "", 1) == GIT_ST_MODIFIED);             /* the root */

    /* drawers, renames, quotes, deleted files, messages, CRLF */
    assert(gitstatus_parse(&st,
        "warning: something\r\n"
        "MM src/main.c\r\n"
        "M  src/sub/a.c\n"
        "R  old.c -> src/new.c\n"
        "?? build/\n"
        " D gone.c\n"
        "D  removed.c\n"
        "UU merge.c\n"
        "?? \"sp ace\\tx\\303.c\"\n") == 1);
    assert(st.count == 8);
    assert(gitstatus_state(&st, "src/main.c", 0) == GIT_ST_MODIFIED);
    {
        long k;
        for (k = 0; k < st.count && strcmp(st.entries[k].path, "src/main.c") != 0; ++k) ;
        assert(k < st.count && st.entries[k].index == 'M' && st.entries[k].worktree == 'M');
    }
    assert(gitstatus_state(&st, "src/new.c", 0) == GIT_ST_STAGED);
    assert(gitstatus_state(&st, "old.c", 0) == GIT_ST_CLEAN);
    assert(gitstatus_state(&st, "gone.c", 0) == GIT_ST_MODIFIED);
    assert(gitstatus_state(&st, "removed.c", 0) == GIT_ST_STAGED);
    assert(gitstatus_state(&st, "merge.c", 0) == GIT_ST_CONFLICT);
    assert(gitstatus_state(&st, "sp ace\tx\303.c", 0) == GIT_ST_UNTRACKED);
    assert(gitstatus_state(&st, "src", 1) == GIT_ST_MODIFIED);
    assert(gitstatus_state(&st, "src/sub", 1) == GIT_ST_STAGED);
    assert(gitstatus_state(&st, "sr", 1) == GIT_ST_CLEAN);              /* not a prefix of "src/" */
    assert(gitstatus_state(&st, "build", 1) == GIT_ST_UNTRACKED);
    assert(gitstatus_state(&st, "build/x/y.o", 0) == GIT_ST_UNTRACKED);
    assert(gitstatus_state(&st, "build/x", 1) == GIT_ST_UNTRACKED);
    assert(gitstatus_state(&st, "", 1) == GIT_ST_CONFLICT);

    /* nothing changed, or no status at all */
    assert(gitstatus_parse(&st, "") == 1 && st.count == 0);
    assert(gitstatus_state(&st, "a", 0) == GIT_ST_CLEAN);
    assert(gitstatus_parse(&st, "fatal: not a git repository\n") == 1 && st.count == 0);
    gitstatus_clear(&st);
}

/**
 * @brief Paths relative to the repository.
 */
static void test_relative(void)
{
    assert(strcmp(gitstatus_relative("Work:Projects/Foo", "Work:Projects/Foo/src/a.c"), "src/a.c") == 0);
    assert(strcmp(gitstatus_relative("work:projects/foo", "Work:Projects/Foo/a.c"), "a.c") == 0);
    assert(strcmp(gitstatus_relative("Work:Projects/Foo", "Work:Projects/Foo"), "") == 0);
    assert(gitstatus_relative("Work:Projects/Foo", "Work:Projects/FooBar/a.c") == NULL);
    assert(gitstatus_relative("Work:Projects/Foo", "Work:Other/a.c") == NULL);
    assert(strcmp(gitstatus_relative("Dh1:", "Dh1:src/a.c"), "src/a.c") == 0);
    assert(gitstatus_relative("", "Dh1:a") == NULL);
}

/**
 * @brief The branch of .git/HEAD.
 */
static void test_head(void)
{
    char b[16];
    assert(gitstatus_head("ref: refs/heads/main\n", b, sizeof(b)) && strcmp(b, "main") == 0);
    assert(gitstatus_head("ref: refs/heads/feature/x\r\n", b, sizeof(b)) && strcmp(b, "feature/x") == 0);
    assert(gitstatus_head("ref: refs/heads/a-very-long-branch-name\n", b, sizeof(b)) && strlen(b) == 15);
    assert(gitstatus_head("0123456789abcdef0123456789abcdef01234567\n", b, sizeof(b)) && strcmp(b, "0123456") == 0);
    assert(!gitstatus_head("nonsense", b, sizeof(b)) && b[0] == '\0');
    assert(!gitstatus_head("ref: \n", b, sizeof(b)));
}

/**
 * @brief Diffs: the kinds of lines.
 */
static void test_diff(void)
{
    assert(gitdiff_line_kind("@@ -1 +1 @@", 11, 1) == GIT_DIFF_HUNK);
    assert(gitdiff_line_kind("diff --git a/x b/x", 18, 0) == GIT_DIFF_HEADER);
    assert(gitdiff_line_kind("--- a/x", 7, 1) == GIT_DIFF_HEADER);
    assert(gitdiff_line_kind("--- a/x", 7, 0) == GIT_DIFF_REMOVED);
    assert(gitdiff_line_kind("+y", 2, 0) == GIT_DIFF_ADDED);
    assert(gitdiff_line_kind(" z", 2, 0) == GIT_DIFF_CONTEXT);
    assert(gitdiff_line_kind("", 0, 0) == GIT_DIFF_CONTEXT);
}

/**
 * @brief Values of .git/config.
 */
static void test_config(void)
{
    static const char cfg[] =
        "[core]\n"
        "\trepositoryformatversion = 0\n"
        "[remote \"upstream\"]\n"
        "\turl = https://example.org/other.git\n"
        "[Remote \"origin\"]\n"
        "\tURL = https://github.com/user/repo.git ; a comment\n"
        "\tfetch = +refs/heads/*:refs/remotes/origin/*\n"
        "[branch \"main\"]\n"
        "\tremote = origin\n"
        "[user]\n"
        "\tname = \"Andr\xE9 \\\"G\\\" # not a comment\"\r\n";
    char v[64];
    assert(gitconfig_get(cfg, "remote", "origin", "url", v, sizeof(v)) &&
           strcmp(v, "https://github.com/user/repo.git") == 0);
    assert(gitconfig_get(cfg, "remote", "upstream", "url", v, sizeof(v)) &&
           strcmp(v, "https://example.org/other.git") == 0);
    assert(!gitconfig_get(cfg, "remote", "ORIGIN", "url", v, sizeof(v)));
    assert(!gitconfig_get(cfg, "remote", NULL, "url", v, sizeof(v)));
    assert(gitconfig_get(cfg, "core", NULL, "repositoryformatversion", v, sizeof(v)) && strcmp(v, "0") == 0);
    assert(gitconfig_get(cfg, "user", NULL, "name", v, sizeof(v)) &&
           strcmp(v, "Andr\xE9 \"G\" # not a comment") == 0);
    assert(!gitconfig_get(cfg, "remote", "origin", "url", v, 10));
    assert(!gitconfig_get("", "remote", "origin", "url", v, sizeof(v)));
}

/**
 * @brief Lines of "am-git branch", names of new branches, packed refs.
 */
static void test_branches(void)
{
    char n[16], sha[41];
    int cur = -1;
    assert(gitbranch_line("* main", 6, n, sizeof(n), &cur) && strcmp(n, "main") == 0 && cur == 1);
    assert(gitbranch_line("  feature/x\r", 12, n, sizeof(n), &cur) && strcmp(n, "feature/x") == 0 && cur == 0);
    assert(gitbranch_line("  \xFC" "ber", 6, n, sizeof(n), &cur) && strcmp(n, "\xFC" "ber") == 0);
    assert(!gitbranch_line("branch: HEAD has no commit yet", 30, n, sizeof(n), &cur));
    assert(!gitbranch_line("  ", 2, n, sizeof(n), &cur));
    assert(!gitbranch_line("   x", 4, n, sizeof(n), &cur));
    assert(!gitbranch_line("  a-very-long-branch-name", 25, n, sizeof(n), &cur));

    assert(gitbranch_valid("main") && gitbranch_valid("feature/x-1") && gitbranch_valid("v1.0") &&
           gitbranch_valid("\xFC" "bersetzung"));
    assert(!gitbranch_valid("") && !gitbranch_valid("-x") && !gitbranch_valid("a b") &&
           !gitbranch_valid("a..b") && !gitbranch_valid("a/") && !gitbranch_valid("/a") &&
           !gitbranch_valid("a.") && !gitbranch_valid(".a") && !gitbranch_valid("a/.b") &&
           !gitbranch_valid("a.lock") && !gitbranch_valid("a.lock/b") && !gitbranch_valid("a//b") &&
           !gitbranch_valid("@") && !gitbranch_valid("a@{b") && !gitbranch_valid("a:b") &&
           !gitbranch_valid("a*") && !gitbranch_valid("a#?") && !gitbranch_valid("a\"b") &&
           !gitbranch_valid("a\tb"));
    assert(gitbranch_valid("a.locks") && gitbranch_valid("lock"));

    assert(gitref_packed("# pack-refs with: peeled fully-peeled sorted\n"
                         "0123456789abcdef0123456789abcdef01234567 refs/heads/main\r\n"
                         "89abcdef0123456789abcdef0123456789abcdef refs/heads/mainline\n",
                         "refs/heads/mainline", sha, sizeof(sha)) &&
           strcmp(sha, "89abcdef0123456789abcdef0123456789abcdef") == 0);
    assert(gitref_packed("0123456789abcdef0123456789abcdef01234567 refs/heads/main\r\n",
                         "refs/heads/main", sha, sizeof(sha)) && sha[0] == '0');
    assert(!gitref_packed("0123456789abcdef0123456789abcdef01234567 refs/heads/main\n",
                          "refs/heads/mai", sha, sizeof(sha)));
    assert(!gitref_packed("", "refs/heads/main", sha, sizeof(sha)));
    assert(gitref_packed("0123456789abcdef0123456789abcdef01234567 refs/tags/v1\n"
                         "^89abcdef0123456789abcdef0123456789abcdef\n",
                         "refs/tags/v1", sha, sizeof(sha)) && sha[0] == '8');
}

/**
 * @brief ISO-8859-1 and UTF-8.
 */
static void test_utf8(void)
{
    char u[32], s[64];
    assert(gittext_to_utf8("Andr\xE9 \xFF!", u, sizeof(u)) && strcmp(u, "Andr\xC3\xA9 \xC3\xBF!") == 0);
    assert(!gittext_to_utf8("\xE9\xE9", u, 4) && strcmp(u, "\xC3\xA9") == 0);
    assert(gittext_to_utf8("", u, sizeof(u)) && u[0] == '\0');
    strcpy(s, "Andr\xC3\xA9 G\xC3\xBC");
    gittext_from_utf8(s);
    assert(strcmp(s, "Andr\xE9 G\xFC") == 0);
    strcpy(s, "Andr\xE9 \xC3x \xC3");       /* ISO-8859-1, broken UTF-8 */
    gittext_from_utf8(s);
    assert(strcmp(s, "Andr\xE9 \xC3x \xC3") == 0);
    strcpy(s, "\xE2\x82\xAC" "5 \xF0\x9F\x98\x80!");   /* euro sign, emoji */
    gittext_from_utf8(s);
    assert(strcmp(s, "?5 ?!") == 0);
    strcpy(s, "\xC5\x81\xC0\x80");            /* beyond Latin-1; overlong */
    gittext_from_utf8(s);
    assert(strcmp(s, "?\xC0\x80") == 0);
}

/**
 * @brief The output of "am-git log" and "am-git show", dates.
 */
static void test_log(void)
{
    GitLog log;
    GitShow show;
    char name[32], date[20];
    long t;
    int tz;

    gitlog_author("Andr\xE9 Gewert <a@b.c> 1731600000 +0100", name, sizeof(name), &t, &tz);
    assert(strcmp(name, "Andr\xE9 Gewert") == 0 && t == 1731600000L && tz == 60);
    gitlog_author("X <x@y> 0 -0230", name, sizeof(name), &t, &tz);
    assert(strcmp(name, "X") == 0 && t == 0 && tz == -150);
    gitlog_author("Just a name", name, sizeof(name), &t, &tz);
    assert(strcmp(name, "Just a name") == 0 && t == -1 && tz == 0);

    gitlog_date(0, 0, date, sizeof(date));
    assert(strcmp(date, "01.01.1970 00:00") == 0);
    gitlog_date(1731600000L, 60, date, sizeof(date));       /* 14.11.2024 16:00 UTC */
    assert(strcmp(date, "14.11.2024 17:00") == 0);
    gitlog_date(951782400L, 0, date, sizeof(date));          /* a leap day */
    assert(strcmp(date, "29.02.2000 00:00") == 0);
    gitlog_date(1735689599L, -60, date, sizeof(date));
    assert(strcmp(date, "31.12.2024 22:59") == 0);
    gitlog_date(-1, 0, date, sizeof(date));
    assert(date[0] == '\0');

    gitlog_init(&log);
    assert(gitlog_parse(&log,
        "commit 0123456789abcdef0123456789abcdef01234567\n"
        "Author: Andr\xC3\xA9 <a@b.c> 1731600000 +0100\n"
        "\n"
        "    Merge branch 'dummy-1'\n"
        "    \n"
        "    # Conflicts:\n"
        "\n"
        "commit 89abcdef0123456789abcdef0123456789abcdef\r\n"
        "Author: X <x@y>\r\n"
        "Date: whenever\r\n"
        "\r\n"
        "    First\r\n"
        "\r\n"
        "log: missing object 1234\n"));
    assert(log.count == 2);
    assert(strcmp(log.entries[0].sha, "0123456789abcdef0123456789abcdef01234567") == 0);
    assert(strcmp(log.entries[0].author, "Andr\xE9") == 0 && log.entries[0].time == 1731600000L);
    assert(strcmp(log.entries[0].subject, "Merge branch 'dummy-1'") == 0);
    assert(strcmp(log.entries[1].author, "X") == 0 && log.entries[1].time == -1);
    assert(strcmp(log.entries[1].subject, "First") == 0);
    assert(gitlog_parse(&log, "log: no commits yet\n") && log.count == 0);
    gitlog_clear(&log);

    gitshow_init(&show);
    assert(gitshow_parse(&show,
        "commit 0123456789abcdef0123456789abcdef01234567\n"
        "parent 89abcdef0123456789abcdef0123456789abcdef\n"
        "parent 1111111111111111111111111111111111111111\n"
        "Author: A <a@b> 1 +0000\n"
        "Commit: A <a@b> 1 +0000\n"
        "\n"
        "    M\tnot a file\n"
        "\n"
        "M\tREADME.md\n"
        "A\tsrc/new file.c\r\n"
        "D\told.c\n"));
    assert(strcmp(show.parent, "89abcdef0123456789abcdef0123456789abcdef") == 0);
    assert(show.count == 3 && show.files[0].status == 'M' && strcmp(show.files[0].path, "README.md") == 0);
    assert(strcmp(show.files[1].path, "src/new file.c") == 0 && show.files[2].status == 'D');
    assert(gitshow_parse(&show, "commit 0123456789abcdef0123456789abcdef01234567\n\n    First\n\n(no files changed)\n"));
    assert(show.parent[0] == '\0' && show.count == 0);
    gitshow_clear(&show);
}

/** @brief Failures reported in am-git's output only. */
static void test_output_failed(void)
{
    assert(gitstatus_output_failed("Ssl: SSL_connect returned 1\n"
                                   "push: info/refs (receive-pack) returned HTTP 404 Not Found\n"));
    assert(gitstatus_output_failed("pull: no URL set for remote 'origin'\r\n"));
    assert(gitstatus_output_failed("fetch: x"));
    assert(gitstatus_output_failed("clone failed: HELP@\n"));
    assert(gitstatus_output_failed("ng refs/heads/main rejected\nPush reported failures - see lines above.\n"));
    assert(!gitstatus_output_failed(""));
    assert(!gitstatus_output_failed("Pushing to https://host/x\nunpack: ok\nok refs/heads/main\nPush complete.\n"));
    assert(!gitstatus_output_failed("Pulling main from x\npull: main and origin/main have diverged - merging\n"));
    assert(gitstatus_output_failed("pull: main and origin/main have diverged - merging\npull: missing object\n"));
}

/**
 * @brief Run the tests.
 * @return 0.
 */
int main(void)
{
    test_parse();
    test_relative();
    test_head();
    test_diff();
    test_config();
    test_branches();
    test_utf8();
    test_log();
    test_output_failed();
    puts("git status tests passed");
    return 0;
}

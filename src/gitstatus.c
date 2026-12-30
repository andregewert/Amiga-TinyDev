/**
 * @file gitstatus.c
 * @brief Portable reading of am-git's status and diff (see gitstatus.h).
 */
#include "gitstatus.h"

#include <stdlib.h>
#include <string.h>

void gitstatus_init(GitStatus *st)
{
    st->entries = NULL;
    st->count = 0;
}

void gitstatus_clear(GitStatus *st)
{
    long i;
    for (i = 0; i < st->count; ++i) free(st->entries[i].path);
    free(st->entries);
    gitstatus_init(st);
}

/**
 * @brief A character in lower case (ISO-8859-1).
 * @param c The character.
 * @return It in lower case.
 */
static int lower(int c)
{
    c &= 0xFF;
    if ((c >= 'A' && c <= 'Z') || (c >= 0xC0 && c <= 0xDE && c != 0xD7)) c += 32;
    return c;
}

/**
 * @brief Compare at most n characters of two strings, ignoring case.
 * @param a The first.
 * @param b The second.
 * @param n The most to compare.
 * @return Less than, equal to or greater than 0.
 */
static int compare_n(const char *a, const char *b, size_t n)
{
    for (; n > 0; --n, ++a, ++b) {
        int d = lower((unsigned char)*a) - lower((unsigned char)*b);
        if (d != 0 || *a == '\0') return d;
    }
    return 0;
}

/**
 * @brief qsort() comparison of two entries by path, ignoring case.
 * @param a The first entry.
 * @param b The second.
 * @return Less than, equal to or greater than 0.
 */
static int by_path(const void *a, const void *b)
{
    return compare_n(((const GitStatusEntry *)a)->path, ((const GitStatusEntry *)b)->path, (size_t)-1);
}

/**
 * @brief The state of a status line's two letters.
 * @param x The index's letter.
 * @param y The work tree's letter.
 * @return A GitState; GIT_ST_CLEAN for a line to leave out.
 */
static int state_of(char x, char y)
{
    if (x == '?' && y == '?') return GIT_ST_UNTRACKED;
    if (x == 'U' || y == 'U' || (x == 'A' && y == 'A') || (x == 'D' && y == 'D')) return GIT_ST_CONFLICT;
    if (y == 'M' || y == 'T' || y == 'A' || y == 'D') return GIT_ST_MODIFIED;
    if (strchr("MADRCT", x) != NULL && x != '\0') return GIT_ST_STAGED;
    return GIT_ST_CLEAN;
}

/**
 * @brief Copy a path, taking off git's double quotes and C escapes.
 * @param s The path as printed.
 * @param n Its length.
 * @return The path (free() it), or NULL if out of memory.
 */
static char *copy_path(const char *s, size_t n)
{
    char *out = malloc(n + 1), *o = out;
    size_t i;
    if (out == NULL) return NULL;
    if (n >= 2 && s[0] == '"' && s[n - 1] == '"') {
        for (i = 1; i + 1 < n; ++i) {
            char c = s[i];
            if (c == '\\' && i + 2 < n) {
                c = s[++i];
                if (c >= '0' && c <= '7') {
                    int v = 0, k;
                    for (k = 0; k < 3 && i + 1 < n && s[i] >= '0' && s[i] <= '7'; ++k) v = v * 8 + (s[i++] - '0');
                    --i;
                    c = (char)v;
                } else if (c == 'n') c = '\n';
                else if (c == 't') c = '\t';
            }
            *o++ = c;
        }
    } else {
        memcpy(out, s, n);
        o = out + n;
    }
    if (o != NULL) *o = '\0';
    return out;
}

int gitstatus_parse(GitStatus *st, const char *text)
{
    long cap = 0;
    const char *line = text;

    gitstatus_clear(st);
    while (line != NULL && *line != '\0') {
        const char *end = strchr(line, '\n'), *path, *arrow;
        size_t len = end != NULL ? (size_t)(end - line) : strlen(line);
        int state;
        if (len > 0 && line[len - 1] == '\r') --len;
        /* "XY path": two letters, a space, the path */
        if (len >= 4 && line[2] == ' ' && strchr(" MADRCTU?!", line[0]) != NULL &&
            strchr(" MADRCTU?!", line[1]) != NULL && (state = state_of(line[0], line[1])) != GIT_ST_CLEAN) {
            size_t plen = len - 3;
            char *p;
            path = line + 3;
            /* a rename: the new name counts */
            for (arrow = path; arrow + 4 <= path + plen; ++arrow)
                if (memcmp(arrow, " -> ", 4) == 0) {
                    plen -= (size_t)(arrow + 4 - path);
                    path = arrow + 4;
                    break;
                }
            if (st->count == cap) {
                long ncap = cap > 0 ? cap * 2 : 16;
                GitStatusEntry *e = realloc(st->entries, (size_t)ncap * sizeof(*e));
                if (e == NULL) {
                    gitstatus_clear(st);
                    return 0;
                }
                st->entries = e;
                cap = ncap;
            }
            if ((p = copy_path(path, plen)) == NULL) {
                gitstatus_clear(st);
                return 0;
            }
            st->entries[st->count].path = p;
            st->entries[st->count].state = state;
            st->entries[st->count].index = line[0];
            st->entries[st->count].worktree = line[1];
            ++st->count;
        }
        line = end != NULL ? end + 1 : NULL;
    }
    if (st->count > 1) qsort(st->entries, (size_t)st->count, sizeof(st->entries[0]), by_path);
    return 1;
}

/**
 * @brief The first entry whose path is not before a text (binary search).
 * @param st The status.
 * @param key The text.
 * @param n How much of the paths to compare (the length of a prefix).
 * @return Its index (st->count if none).
 */
static long lower_bound(const GitStatus *st, const char *key, size_t n)
{
    long lo = 0, hi = st->count;
    while (lo < hi) {
        long mid = (lo + hi) / 2;
        if (compare_n(st->entries[mid].path, key, n) < 0) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

int gitstatus_state(const GitStatus *st, const char *path, int directory)
{
    size_t n = strlen(path), k;
    long i;
    int best = GIT_ST_CLEAN;

    if (st->count == 0) return GIT_ST_CLEAN;
    if (!directory) {
        i = lower_bound(st, path, (size_t)-1);
        if (i < st->count && compare_n(st->entries[i].path, path, (size_t)-1) == 0) return st->entries[i].state;
    } else if (n == 0) {
        /* the root: everything is below it */
        for (i = 0; i < st->count; ++i)
            if (st->entries[i].state > best) best = st->entries[i].state;
        return best;
    } else {
        /* the entries below "path/" (an untracked "path/" among them) */
        char *prefix = malloc(n + 2);
        if (prefix == NULL) return GIT_ST_CLEAN;
        memcpy(prefix, path, n);
        prefix[n] = '/';
        prefix[n + 1] = '\0';
        for (i = lower_bound(st, prefix, n + 1);
             i < st->count && compare_n(st->entries[i].path, prefix, n + 1) == 0; ++i)
            if (st->entries[i].state > best) best = st->entries[i].state;
        free(prefix);
        if (best != GIT_ST_CLEAN) return best;
    }
    /* an untracked drawer above it ("dir/") */
    for (k = n; k > 0; --k) {
        if (path[k - 1] != '/') continue;
        i = lower_bound(st, path, k);
        if (i < st->count && strlen(st->entries[i].path) == k &&
            compare_n(st->entries[i].path, path, k) == 0)
            return st->entries[i].state;
    }
    return best;
}

const char *gitstatus_relative(const char *root, const char *path)
{
    size_t n = strlen(root);
    if (n == 0 || compare_n(root, path, n) != 0) return NULL;
    path += n;
    if (*path == '\0') return path;
    if (root[n - 1] == ':' || root[n - 1] == '/') return path;
    return *path == '/' ? path + 1 : NULL;
}

int gitstatus_head(const char *text, char *out, size_t size)
{
    size_t n;
    if (size == 0) return 0;
    out[0] = '\0';
    if (strncmp(text, "ref:", 4) == 0) {
        const char *ref = text + 4;
        while (*ref == ' ' || *ref == '\t') ++ref;
        if (strncmp(ref, "refs/heads/", 11) == 0) ref += 11;
        n = strcspn(ref, "\r\n \t");
        if (n == 0) return 0;
        if (n >= size) n = size - 1;
        memcpy(out, ref, n);
        out[n] = '\0';
        return 1;
    }
    for (n = 0; text[n] != '\0' && strchr("0123456789abcdefABCDEF", text[n]) != NULL; ++n) ;
    if (n < 7) return 0;
    n = 7 < size - 1 ? 7 : size - 1;
    memcpy(out, text, n);
    out[n] = '\0';
    return 1;
}

int gitdiff_line_kind(const char *line, size_t length, int in_header)
{
    if (length >= 2 && line[0] == '@' && line[1] == '@') return GIT_DIFF_HUNK;
    if (length >= 5 && memcmp(line, "diff ", 5) == 0) return GIT_DIFF_HEADER;
    if (in_header) return GIT_DIFF_HEADER;
    if (length >= 1 && line[0] == '+') return GIT_DIFF_ADDED;
    if (length >= 1 && line[0] == '-') return GIT_DIFF_REMOVED;
    return GIT_DIFF_CONTEXT;
}

/**
 * @brief Compare a name ignoring ASCII case.
 * @param a The name in the file (need not be terminated).
 * @param n Its length.
 * @param b The name looked for.
 * @return Non-zero if equal.
 */
static int name_is(const char *a, size_t n, const char *b)
{
    size_t i;
    for (i = 0; i < n; ++i) {
        char x = a[i], y = b[i];
        if (y == '\0') return 0;
        if (x >= 'A' && x <= 'Z') x = (char)(x - 'A' + 'a');
        if (y >= 'A' && y <= 'Z') y = (char)(y - 'A' + 'a');
        if (x != y) return 0;
    }
    return b[n] == '\0';
}

int gitconfig_get(const char *text, const char *section, const char *sub, const char *key,
                  char *out, size_t size)
{
    const char *line = text;
    int in_section = 0, found = 0;
    while (*line != '\0') {
        const char *end = line, *p = line;
        while (*end != '\0' && *end != '\n') ++end;
        while (p < end && (*p == ' ' || *p == '\t')) ++p;
        if (p < end && *p == '[') {
            /* [section] or [section "sub"] */
            const char *n = ++p;
            while (p < end && *p != ']' && *p != ' ' && *p != '\t' && *p != '"') ++p;
            in_section = name_is(n, (size_t)(p - n), section);
            while (p < end && (*p == ' ' || *p == '\t')) ++p;
            if (p < end && *p == '"') {
                const char *q = ++p;
                while (p < end && *p != '"') ++p;
                in_section = in_section && sub != NULL && (size_t)(p - q) == strlen(sub) &&
                             memcmp(q, sub, (size_t)(p - q)) == 0;
            } else if (sub != NULL) {
                in_section = 0;
            }
        } else if (in_section && p < end && *p != '#' && *p != ';') {
            const char *k = p;
            size_t n = 0;
            int quoted = 0;
            while (p < end && *p != '=' && *p != ' ' && *p != '\t') ++p;
            if (name_is(k, (size_t)(p - k), key)) {
                while (p < end && (*p == ' ' || *p == '\t')) ++p;
                if (p < end && *p == '=') ++p;
                while (p < end && (*p == ' ' || *p == '\t')) ++p;
                found = 1;
                for (; p < end; ++p) {
                    char c = *p;
                    if (c == '"') { quoted = !quoted; continue; }
                    if (!quoted && (c == '#' || c == ';')) break;
                    if (c == '\\' && p + 1 < end) c = *++p;
                    else if (c == '\r') continue;
                    if (n + 1 >= size) { found = 0; break; }
                    out[n++] = c;
                }
                /* spaces at the end outside quotes go */
                while (n > 0 && (out[n - 1] == ' ' || out[n - 1] == '\t') && !quoted) --n;
                if (size > 0) out[n < size ? n : size - 1] = '\0';
            }
        }
        line = *end == '\n' ? end + 1 : end;
    }
    return found;
}

int gitbranch_line(const char *line, size_t length, char *name, size_t size, int *current)
{
    size_t n;
    if (length > 0 && line[length - 1] == '\r') --length;
    if (length < 3 || line[1] != ' ' || (line[0] != '*' && line[0] != ' ') || line[2] == ' ') return 0;
    n = length - 2;
    if (n >= size || memchr(line + 2, ' ', n) != NULL) return 0;
    memcpy(name, line + 2, n);
    name[n] = '\0';
    *current = line[0] == '*';
    return 1;
}

int gitbranch_valid(const char *name)
{
    size_t n = strlen(name), i;
    if (n == 0 || name[0] == '-' || name[0] == '/' || name[n - 1] == '/' || name[n - 1] == '.' ||
        strcmp(name, "@") == 0 || strstr(name, "..") != NULL || strstr(name, "//") != NULL ||
        strstr(name, "@{") != NULL)
        return 0;
    for (i = 0; i < n; ++i) {
        unsigned char c = (unsigned char)name[i];
        if (c <= ' ' || c == 127 || strchr("~^:?*[\\#()|%'\"`", c) != NULL) return 0;
        /* a part ("/"-separated) starting with '.' or ending in ".lock" */
        if ((i == 0 || name[i - 1] == '/') && c == '.') return 0;
        if ((i + 1 == n || name[i + 1] == '/') && i + 1 >= 5 && memcmp(name + i - 4, ".lock", 5) == 0) return 0;
    }
    return 1;
}

static int is_sha(const char *s);

int gitref_packed(const char *text, const char *ref, char *sha, size_t size)
{
    const char *line = text;
    size_t rl = strlen(ref);
    while (*line != '\0') {
        const char *end = strchr(line, '\n');
        size_t len = end != NULL ? (size_t)(end - line) : strlen(line), k;
        if (len > 0 && line[len - 1] == '\r') --len;
        for (k = 0; k < len && k < 40 && strchr("0123456789abcdefABCDEF", line[k]) != NULL; ++k) ;
        if (k == 40 && len == 41 + rl && line[40] == ' ' && memcmp(line + 41, ref, rl) == 0 && size > 40) {
            memcpy(sha, line, 40);
            sha[40] = '\0';
            /* an annotated tag: the commit it peels to follows */
            if (end != NULL && end[1] == '^' && is_sha(end + 2)) memcpy(sha, end + 2, 40);
            return 1;
        }
        if (end == NULL) break;
        line = end + 1;
    }
    return 0;
}

void gitlog_init(GitLog *log)
{
    log->entries = NULL;
    log->count = 0;
}

void gitlog_clear(GitLog *log)
{
    long i;
    for (i = 0; i < log->count; ++i) {
        free(log->entries[i].author);
        free(log->entries[i].subject);
    }
    free(log->entries);
    gitlog_init(log);
}

/**
 * @brief Copy a part of a text.
 * @param s The text.
 * @param n How much of it.
 * @return The copy (free() it), or NULL if out of memory.
 */
static char *copy_n(const char *s, size_t n)
{
    char *c = malloc(n + 1);
    if (c != NULL) {
        memcpy(c, s, n);
        c[n] = '\0';
    }
    return c;
}

void gitlog_author(const char *raw, char *name, size_t size, long *time, int *tz)
{
    const char *lt = strchr(raw, '<'), *gt, *p;
    size_t n = lt != NULL ? (size_t)(lt - raw) : strlen(raw);
    *time = -1;
    *tz = 0;
    while (n > 0 && (raw[n - 1] == ' ' || raw[n - 1] == '\r' || raw[n - 1] == '\n')) --n;
    if (size > 0) {
        if (n >= size) n = size - 1;
        memcpy(name, raw, n);
        name[n] = '\0';
    }
    if (lt == NULL || (gt = strchr(lt, '>')) == NULL) return;
    p = gt + 1;
    while (*p == ' ') ++p;
    if (*p >= '0' && *p <= '9') {
        long t = 0;
        while (*p >= '0' && *p <= '9') t = t * 10 + (*p++ - '0');
        *time = t;
        while (*p == ' ') ++p;
        if ((p[0] == '+' || p[0] == '-') && p[1] >= '0' && p[1] <= '9' && p[2] >= '0' && p[2] <= '9' &&
            p[3] >= '0' && p[3] <= '9' && p[4] >= '0' && p[4] <= '9') {
            int m = ((p[1] - '0') * 10 + (p[2] - '0')) * 60 + (p[3] - '0') * 10 + (p[4] - '0');
            *tz = p[0] == '-' ? -m : m;
        }
    }
}

void gitlog_date(long time, int tz, char *out, size_t size)
{
    long t, days, secs, z, era, doe, yoe, y, doy, mp, d, m;
    char buf[24];
    if (size == 0) return;
    out[0] = '\0';
    if (time < 0) return;
    t = time + (long)tz * 60;
    if (t < 0) t = 0;
    days = t / 86400;
    secs = t % 86400;
    /* days since 1970 to the civil date (H. Hinnant's algorithm) */
    z = days + 719468;
    era = z / 146097;
    doe = z - era * 146097;
    yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    y = yoe + era * 400;
    doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    mp = (5 * doy + 2) / 153;
    d = doy - (153 * mp + 2) / 5 + 1;
    m = mp < 10 ? mp + 3 : mp - 9;
    if (m <= 2) ++y;
    buf[0] = (char)('0' + d / 10);
    buf[1] = (char)('0' + d % 10);
    buf[2] = '.';
    buf[3] = (char)('0' + m / 10);
    buf[4] = (char)('0' + m % 10);
    buf[5] = '.';
    buf[6] = (char)('0' + y / 1000 % 10);
    buf[7] = (char)('0' + y / 100 % 10);
    buf[8] = (char)('0' + y / 10 % 10);
    buf[9] = (char)('0' + y % 10);
    buf[10] = ' ';
    buf[11] = (char)('0' + secs / 36000);
    buf[12] = (char)('0' + secs / 3600 % 10);
    buf[13] = ':';
    buf[14] = (char)('0' + secs % 3600 / 600);
    buf[15] = (char)('0' + secs % 3600 / 60 % 10);
    buf[16] = '\0';
    strncpy(out, buf, size - 1);
    out[size - 1] = '\0';
}

/**
 * @brief Whether a text starts with 40 hex digits.
 * @param s The text.
 * @return Non-zero if it does.
 */
static int is_sha(const char *s)
{
    int k;
    for (k = 0; k < 40; ++k)
        if (s[k] == '\0' || strchr("0123456789abcdefABCDEF", s[k]) == NULL) return 0;
    return 1;
}

int gittext_to_utf8(const char *in, char *out, size_t size)
{
    size_t n = 0;
    for (; *in != '\0'; ++in) {
        unsigned char c = (unsigned char)*in;
        if (c < 0x80) {
            if (n + 1 >= size) break;
            out[n++] = (char)c;
        } else {
            if (n + 2 >= size) break;
            out[n++] = (char)(0xC0 | (c >> 6));
            out[n++] = (char)(0x80 | (c & 0x3F));
        }
    }
    if (size > 0) out[n < size ? n : size - 1] = '\0';
    return *in == '\0' && size > 0;
}

void gittext_from_utf8(char *s)
{
    unsigned char *r = (unsigned char *)s, *w = (unsigned char *)s;
    while (*r != '\0') {
        unsigned char c = *r;
        int more = c >= 0xC2 && c <= 0xDF ? 1 : c >= 0xE0 && c <= 0xEF ? 2 : c >= 0xF0 && c <= 0xF4 ? 3 : 0;
        int k;
        for (k = 1; k <= more && (r[k] & 0xC0) == 0x80; ++k) ;
        if (more == 0 || k <= more) {
            *w++ = *r++;                    /* ASCII, or no UTF-8: as it is */
        } else if (more == 1 && c <= 0xC3) {
            *w++ = (unsigned char)(((c & 0x03) << 6) | (r[1] & 0x3F));
            r += 2;
        } else {
            *w++ = '?';                     /* beyond ISO-8859-1 */
            r += more + 1;
        }
    }
    *w = '\0';
}

int gitlog_parse(GitLog *log, const char *text)
{
    const char *line = text;
    long cap = 0;
    GitLogEntry *cur = NULL;
    gitlog_clear(log);
    while (line != NULL && *line != '\0') {
        const char *end = strchr(line, '\n');
        size_t len = end != NULL ? (size_t)(end - line) : strlen(line);
        if (len > 0 && line[len - 1] == '\r') --len;
        if (len >= 47 && memcmp(line, "commit ", 7) == 0 && is_sha(line + 7)) {
            if (log->count == cap) {
                long ncap = cap > 0 ? cap * 2 : 32;
                GitLogEntry *e = realloc(log->entries, (size_t)ncap * sizeof(*e));
                if (e == NULL) {
                    gitlog_clear(log);
                    return 0;
                }
                log->entries = e;
                cap = ncap;
            }
            cur = &log->entries[log->count++];
            memcpy(cur->sha, line + 7, 40);
            cur->sha[40] = '\0';
            cur->author = NULL;
            cur->subject = NULL;
            cur->time = -1;
            cur->tz = 0;
        } else if (cur != NULL && cur->author == NULL && len >= 8 && memcmp(line, "Author: ", 8) == 0) {
            char *raw = copy_n(line + 8, len - 8);
            if (raw == NULL || (cur->author = malloc(len - 8 + 1)) == NULL) {
                free(raw);
                gitlog_clear(log);
                return 0;
            }
            gitlog_author(raw, cur->author, len - 8 + 1, &cur->time, &cur->tz);
            gittext_from_utf8(cur->author);
            free(raw);
        } else if (cur != NULL && cur->subject == NULL && len >= 4 && memcmp(line, "    ", 4) == 0) {
            if ((cur->subject = copy_n(line + 4, len - 4)) == NULL) {
                gitlog_clear(log);
                return 0;
            }
            gittext_from_utf8(cur->subject);
        }
        line = end != NULL ? end + 1 : NULL;
    }
    return 1;
}

void gitshow_init(GitShow *show)
{
    show->parent[0] = '\0';
    show->files = NULL;
    show->count = 0;
}

void gitshow_clear(GitShow *show)
{
    long i;
    for (i = 0; i < show->count; ++i) free(show->files[i].path);
    free(show->files);
    gitshow_init(show);
}

int gitshow_parse(GitShow *show, const char *text)
{
    const char *line = text;
    long cap = 0;
    gitshow_clear(show);
    while (line != NULL && *line != '\0') {
        const char *end = strchr(line, '\n');
        size_t len = end != NULL ? (size_t)(end - line) : strlen(line);
        if (len > 0 && line[len - 1] == '\r') --len;
        if (len >= 47 && memcmp(line, "parent ", 7) == 0 && is_sha(line + 7)) {
            if (show->parent[0] == '\0') {
                memcpy(show->parent, line + 7, 40);
                show->parent[40] = '\0';
            }
        } else if (len >= 3 && strchr("AMDT", line[0]) != NULL && line[1] == '\t') {
            char *p;
            if (show->count == cap) {
                long ncap = cap > 0 ? cap * 2 : 16;
                GitShowFile *f = realloc(show->files, (size_t)ncap * sizeof(*f));
                if (f == NULL) {
                    gitshow_clear(show);
                    return 0;
                }
                show->files = f;
                cap = ncap;
            }
            if ((p = copy_n(line + 2, len - 2)) == NULL) {
                gitshow_clear(show);
                return 0;
            }
            show->files[show->count].status = line[0];
            show->files[show->count].path = p;
            ++show->count;
        }
        line = end != NULL ? end + 1 : NULL;
    }
    return 1;
}

int gitstatus_output_failed(const char *text)
{
    static const char *const starts[] = {
        "push: ", "fetch: ", "pull: ", "clone: ", "clone failed: ", "Push reported failures"
    };
    static const char merging[] = "have diverged - merging";
    const size_t m = sizeof(merging) - 1;
    while (*text != '\0') {
        size_t n = strcspn(text, "\r\n"), i;
        for (i = 0; i < sizeof(starts) / sizeof(starts[0]); ++i)
            if (strncmp(text, starts[i], strlen(starts[i])) == 0 &&
                (n < m || strncmp(text + n - m, merging, m) != 0)) return 1;
        text += n;
        text += strspn(text, "\r\n");
    }
    return 0;
}

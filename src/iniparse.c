/**
 * MIT License
 *
 * Copyright (c) 2025 - 2026 Yixiang Qiu
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include <ctype.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <iniparse.h>

#define NSECS 8
#define NENTRIES 8
#define GROW_FACTOR 2
#define READSZ 4096

/* Keys before the first [section] header belong to this section. */
#define GLOBAL_SEC ""

static char *dup_str(const char *s)
{
    size_t len = strlen(s) + 1;
    char *p = malloc(len);

    if (p != NULL)
        memcpy(p, s, len);

    return p;
}

/* Make room for one more item in an array of n items of the given size. Return
 * the possibly moved array, or NULL with the old array untouched on failure. */
static void *grow(void *arr, size_t *cap, size_t n, size_t size, size_t init)
{
    size_t newcap;
    void *p;

    if (n < *cap)
        return arr;

    newcap = *cap ? *cap * GROW_FACTOR : init;
    p = realloc(arr, newcap * size);
    if (p == NULL)
        return NULL;
    *cap = newcap;

    return p;
}

static void free_entry(struct ini_entry *entry)
{
    free((void *)entry->key);
    free((void *)entry->val);
}

static void free_sec(struct ini_sec *sec)
{
    for (size_t i = 0; i < sec->nentries; i++)
        free_entry(&sec->entries[i]);
    free(sec->entries);
    free((void *)sec->sec);
}

static struct ini_sec *find_sec(struct iniFILE *fp, const char *name)
{
    for (size_t i = 0; i < fp->nsecs; i++) {
        if (strcmp(fp->secs[i].sec, name) == 0)
            return &fp->secs[i];
    }

    return NULL;
}

static struct ini_sec *add_sec(struct iniFILE *fp, const char *name)
{
    struct ini_sec *sec = find_sec(fp, name);
    char *dup;
    void *p;

    if (sec != NULL)
        return sec;

    p = grow(fp->secs, &fp->nsecscap, fp->nsecs, sizeof(*fp->secs), NSECS);
    if (p == NULL)
        return NULL;
    fp->secs = p;

    dup = dup_str(name);
    if (dup == NULL)
        return NULL;

    sec = &fp->secs[fp->nsecs++];
    memset(sec, 0, sizeof(*sec));
    sec->sec = dup;

    return sec;
}

static struct ini_entry *find_entry(struct ini_sec *sec, const char *key)
{
    for (size_t i = 0; i < sec->nentries; i++) {
        if (strcmp(sec->entries[i].key, key) == 0)
            return &sec->entries[i];
    }

    return NULL;
}

static struct ini_entry *lookup(struct iniFILE *fp, const char *sec,
                                const char *key)
{
    struct ini_sec *s;

    if (fp == NULL || sec == NULL || key == NULL)
        return NULL;

    s = find_sec(fp, sec);
    return s ? find_entry(s, key) : NULL;
}

/* Insert or update a key. The new value is copied before the old one is
 * freed, so val may point into the entry being updated. */
static int put(struct iniFILE *fp, const char *sec, const char *key,
               const char *val)
{
    struct ini_sec *s;
    struct ini_entry *entry;
    char *newkey, *newval = NULL;
    void *p;

    s = add_sec(fp, sec);
    if (s == NULL)
        return -1;

    if (val != NULL && (newval = dup_str(val)) == NULL)
        return -1;

    entry = find_entry(s, key);
    if (entry != NULL) {
        free((void *)entry->val);
        entry->val = newval;
        return 0;
    }

    p = grow(s->entries, &s->nentriescap, s->nentries, sizeof(*s->entries),
             NENTRIES);
    newkey = p ? dup_str(key) : NULL;
    if (p != NULL)
        s->entries = p;
    if (newkey == NULL) {
        free(newval);
        return -1;
    }

    s->entries[s->nentries++] = (struct ini_entry){newkey, newval};

    return 0;
}

/* Read the whole stream into a '\0' terminated buffer. */
static char *read_all(FILE *f, size_t *size)
{
    char *buf = NULL;
    size_t len = 0, cap = 0, n;
    void *p;

    do {
        if (cap - len < READSZ + 1) {
            cap = cap ? cap * GROW_FACTOR : READSZ + 1;
            p = realloc(buf, cap);
            if (p == NULL) {
                free(buf);
                return NULL;
            }
            buf = p;
        }
        n = fread(buf + len, 1, cap - len - 1, f);
        len += n;
    } while (n > 0);

    if (ferror(f)) {
        free(buf);
        return NULL;
    }

    buf[len] = '\0';
    *size = len;

    return buf;
}

struct iniFILE *iniparse_open(const char *filename)
{
    struct iniFILE *fp;
    FILE *f;

    fp = iniparse_create(filename);
    if (fp == NULL)
        return NULL;

    f = fopen(filename, "rb");
    if (f == NULL) {
        iniparse_close(fp);
        return NULL;
    }

    fp->buf = read_all(f, &fp->bufsz);
    fclose(f);
    if (fp->buf == NULL) {
        iniparse_close(fp);
        return NULL;
    }

    return fp;
}

struct iniFILE *iniparse_create(const char *filename)
{
    struct iniFILE *fp;

    if (filename == NULL)
        return NULL;

    fp = calloc(1, sizeof(*fp));
    if (fp == NULL)
        return NULL;

    fp->filename = dup_str(filename);
    if (fp->filename == NULL) {
        free(fp);
        return NULL;
    }

    return fp;
}

struct iniFILE *iniparse_load(const char *filename)
{
    struct iniFILE *fp = iniparse_open(filename);

    if (fp != NULL && iniparse_parse(fp) == -1) {
        iniparse_close(fp);
        return NULL;
    }

    return fp;
}

void iniparse_close(struct iniFILE *fp)
{
    if (fp == NULL)
        return;

    for (size_t i = 0; i < fp->nsecs; i++)
        free_sec(&fp->secs[i]);
    free(fp->secs);
    free(fp->buf);
    free((void *)fp->filename);
    free(fp);
}

/* Strip whitespace around [s, end) in place and terminate it. */
static char *trim(char *s, char *end)
{
    while (s < end && isspace((unsigned char)*s))
        s++;
    while (end > s && isspace((unsigned char)end[-1]))
        end--;
    *end = '\0';

    return s;
}

static int parse_line(struct iniFILE *fp, char *line, const char **sec)
{
    char *end, *eq, *key, *val = NULL;

    switch (*line) {
    case '\0': /* blank line or comment */
    case ';':
    case '#':
        return 0;
    case '[': /* section, text after ']' is ignored */
        end = strchr(line, ']');
        if (end == NULL)
            return -1;
        *sec = trim(line + 1, end);
        return add_sec(fp, *sec) ? 0 : -1;
    default: /* entry, key without '=' has no value */
        eq = strchr(line, '=');
        if (eq != NULL)
            val = trim(eq + 1, eq + strlen(eq));
        else
            eq = line + strlen(line);
        key = trim(line, eq);
        return put(fp, *sec, key, val);
    }
}

int iniparse_parse(struct iniFILE *fp)
{
    const char *sec = GLOBAL_SEC;
    char *line, *end, *next;
    char *eof;
    int ret = 0;

    if (fp == NULL)
        return -1;
    if (fp->buf == NULL) /* created, or already parsed */
        return 0;

    line = fp->buf;
    eof = fp->buf + fp->bufsz;
    if (fp->bufsz >= 3 && memcmp(line, "\xEF\xBB\xBF", 3) == 0)
        line += 3; /* UTF-8 byte order mark */

    for (; line < eof && ret == 0; line = next) {
        end = memchr(line, '\n', (size_t)(eof - line));
        if (end == NULL)
            end = eof;
        next = end + 1;
        ret = parse_line(fp, trim(line, end), &sec);
    }

    /* the buffer is cut into pieces by parsing and no longer needed */
    free(fp->buf);
    fp->buf = NULL;
    fp->bufsz = 0;

    return ret;
}

const char *iniparse_get(struct iniFILE *fp, const char *sec, const char *key)
{
    struct ini_entry *entry = lookup(fp, sec, key);

    return entry ? entry->val : NULL;
}

int iniparse_has(struct iniFILE *fp, const char *sec, const char *key)
{
    return lookup(fp, sec, key) != NULL;
}

int iniparse_set(struct iniFILE *fp, const char *sec, const char *key,
                 const char *val)
{
    if (fp == NULL || sec == NULL || key == NULL)
        return -1;

    return put(fp, sec, key, val);
}

int iniparse_unset(struct iniFILE *fp, const char *sec, const char *key)
{
    struct ini_sec *s;
    struct ini_entry *entry;
    size_t idx;

    if (fp == NULL || sec == NULL || key == NULL)
        return -1;
    if ((s = find_sec(fp, sec)) == NULL || (entry = find_entry(s, key)) == NULL)
        return -1;

    idx = (size_t)(entry - s->entries);
    free_entry(entry);
    memmove(entry, entry + 1, (s->nentries - idx - 1) * sizeof(*entry));
    s->nentries--;

    return 0;
}

int iniparse_fprint(struct iniFILE *fp, FILE *stream)
{
    int nw = 0, n;

    if (fp == NULL || stream == NULL)
        return -1;

    for (size_t i = 0; i < fp->nsecs; i++) {
        struct ini_sec *sec = &fp->secs[i];

        for (size_t j = 0; j < sec->nentries; j++) {
            struct ini_entry *entry = &sec->entries[j];

            n = fprintf(stream, "%s.%s=%s\n", sec->sec, entry->key,
                        entry->val ? entry->val : "");
            if (n < 0)
                return -1;
            nw += n;
        }
    }

    return nw;
}

int iniparse_sprint(struct iniFILE *fp, char *buf)
{
    return iniparse_snprint(fp, buf, SIZE_MAX);
}

int iniparse_snprint(struct iniFILE *fp, char *buf, size_t bufsz)
{
    size_t nw = 0;
    int n;

    if (fp == NULL || (buf == NULL && bufsz > 0))
        return -1;
    if (bufsz > 0)
        buf[0] = '\0';

    for (size_t i = 0; i < fp->nsecs; i++) {
        struct ini_sec *sec = &fp->secs[i];

        for (size_t j = 0; j < sec->nentries; j++) {
            struct ini_entry *entry = &sec->entries[j];
            size_t rem = nw < bufsz ? bufsz - nw : 0;

            n = snprintf(rem ? buf + nw : NULL, rem, "%s.%s=%s\n", sec->sec,
                         entry->key, entry->val ? entry->val : "");
            if (n < 0)
                return -1;
            nw += (size_t)n;
        }
    }

    return (int)nw;
}

static int write_sec(const struct ini_sec *sec, FILE *f)
{
    int global = strcmp(sec->sec, GLOBAL_SEC) == 0;
    int nw = 0, n;

    if (!global && (nw = fprintf(f, "[%s]\n", sec->sec)) < 0)
        return -1;

    for (size_t i = 0; i < sec->nentries; i++) {
        const struct ini_entry *entry = &sec->entries[i];

        if (entry->val != NULL)
            n = fprintf(f, "%s%s=%s\n", global ? "" : "\t", entry->key,
                        entry->val);
        else
            n = fprintf(f, "%s%s\n", global ? "" : "\t", entry->key);
        if (n < 0)
            return -1;
        nw += n;
    }

    return nw;
}

static int write_file(struct iniFILE *fp, FILE *f)
{
    struct ini_sec *global = find_sec(fp, GLOBAL_SEC);
    int nw = 0, n;

    /* keys without a section must come before the first header */
    if (global != NULL) {
        if ((n = write_sec(global, f)) < 0)
            return -1;
        nw += n;
    }

    for (size_t i = 0; i < fp->nsecs; i++) {
        if (&fp->secs[i] == global)
            continue;
        if ((n = write_sec(&fp->secs[i], f)) < 0)
            return -1;
        nw += n;
    }

    return nw;
}

int iniparse_write(struct iniFILE *fp)
{
    if (fp == NULL)
        return -1;

    return iniparse_writeto(fp, fp->filename);
}

int iniparse_writeto(struct iniFILE *fp, const char *filename)
{
    static const char suffix[] = ".lock";
    size_t len;
    char *lock;
    FILE *f;
    int nw;

    if (fp == NULL || filename == NULL)
        return -1;

    len = strlen(filename);
    lock = malloc(len + sizeof(suffix));
    if (lock == NULL)
        return -1;
    memcpy(lock, filename, len);
    memcpy(lock + len, suffix, sizeof(suffix));

    f = fopen(lock, "w");
    if (f == NULL) {
        free(lock);
        return -1;
    }

    /* replace the target only after everything reached the lock file */
    nw = write_file(fp, f);
    if (fclose(f) != 0)
        nw = -1;
    if (nw < 0 || rename(lock, filename) != 0) {
        remove(lock);
        nw = -1;
    }

    free(lock);

    return nw;
}

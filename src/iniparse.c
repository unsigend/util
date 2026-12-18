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

#include <iniparse.h>

#include <ctype.h>
#include <fcntl.h>
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

static inline void freeentry(struct ini_entry *entry)
{
    if (!entry)
        return;
    if (entry->key)
        free((void *)entry->key);
    if (entry->val)
        free((void *)entry->val);
}

static inline void freesec(struct ini_sec *sec)
{
    if (!sec)
        return;
    if (sec->sec)
        free((void *)sec->sec);
    if (sec->entries) {
        for (size_t i = 0; i < sec->nentries; i++)
            freeentry(&sec->entries[i]);
        free(sec->entries);
    }
}

struct iniFILE *iniparse_open(const char *filename)
{
    int fd;
    off_t sz;
    if (!filename)
        return NULL;

    struct iniFILE *fp = malloc(sizeof(*fp));
    if (!fp)
        return NULL;
    memset(fp, 0, sizeof(*fp));

    fp->filename = strdup(filename);
    if (!fp->filename) {
        iniparse_close(fp);
        return NULL;
    }

    if ((fd = open(filename, O_RDONLY)) == -1) {
        iniparse_close(fp);
        return NULL;
    }

    sz = lseek(fd, 0, SEEK_END);
    if (sz == -1 || !sz) {
        close(fd);
        iniparse_close(fp);
        return NULL;
    }

    char *buf =
        (char *)mmap(NULL, sz + 1, PROT_READ | PROT_WRITE, MAP_PRIVATE, fd, 0);
    close(fd);
    if (buf == MAP_FAILED) {
        iniparse_close(fp);
        return NULL;
    }
    buf[sz] = '\0'; /* EOF guard */

    fp->buf = buf;
    fp->bufsz = (size_t)sz;
    return fp;
}

struct iniFILE *iniparse_create(const char *filename)
{
    if (!filename)
        return NULL;

    struct iniFILE *fp = malloc(sizeof(*fp));
    if (!fp)
        return NULL;
    memset(fp, 0, sizeof(*fp));

    fp->filename = strdup(filename);
    if (!fp->filename) {
        free(fp);
        return NULL;
    }

    return fp;
}

void iniparse_close(struct iniFILE *fp)
{
    if (!fp)
        return;

    if (fp->buf)
        munmap((void *)fp->buf, fp->bufsz + 1);

    if (fp->secs) {
        for (size_t i = 0; i < fp->nsecs; i++)
            freesec(&fp->secs[i]);
        free(fp->secs);
    }
    if (fp->filename)
        free((void *)fp->filename);
    free(fp);
}

#define NLIST 64
#define FACTOR 2

static inline char *skipline(char *p)
{
    while (*p && *p != '\n')
        p++;
    if (*p == '\n')
        p++;
    return p;
}

static inline char *skipspace(char *p)
{
    while (*p && *p != '\n' && isspace(*p))
        p++;
    return p;
}

static int putentry(struct ini_sec *sec, char *key, char *val)
{
    if (sec->nentries >= sec->nentriescap) {
        if (sec->entries) {
            sec->nentriescap *= FACTOR;
            struct ini_entry *newentries =
                realloc(sec->entries, sec->nentriescap * sizeof(*sec->entries));
            if (!newentries)
                return -1;
            sec->entries = newentries;
        } else {
            sec->nentriescap = NLIST;
            sec->entries = calloc(sec->nentriescap, sizeof(*sec->entries));
            if (!sec->entries)
                return -1;
        }
    }
    sec->entries[sec->nentries].key = strdup(key);
    if (!sec->entries[sec->nentries].key)
        return -1;
    if (val) {
        sec->entries[sec->nentries].val = strdup(val);
        if (!sec->entries[sec->nentries].val) {
            free((void *)sec->entries[sec->nentries].key);
            return -1;
        }
    } else
        sec->entries[sec->nentries].val = NULL;

    sec->nentries++;
    return 0;
}

static int put(struct iniFILE *fp, char *sec, char *key, char *val)
{
    if (!sec)
        return -1;
    for (size_t i = 0; i < fp->nsecs; i++) {
        if (!strcmp(fp->secs[i].sec, sec)) {
            return putentry(&fp->secs[i], key, val);
        }
    }
    if (fp->nsecs >= fp->nsecscap) {
        if (fp->secs) {
            fp->nsecscap *= FACTOR;
            struct ini_sec *newsecs =
                realloc(fp->secs, fp->nsecscap * sizeof(*fp->secs));
            if (!newsecs)
                return -1;
            fp->secs = newsecs;
        } else {
            fp->nsecscap = NLIST;
            fp->secs = calloc(fp->nsecscap, sizeof(*fp->secs));
            if (!fp->secs)
                return -1;
        }
    }
    fp->secs[fp->nsecs].sec = strdup(sec);
    if (!fp->secs[fp->nsecs].sec)
        return -1;
    fp->secs[fp->nsecs].entries = NULL;
    fp->secs[fp->nsecs].nentries = 0;
    fp->secs[fp->nsecs].nentriescap = 0;
    fp->nsecs++;
    return putentry(&fp->secs[fp->nsecs - 1], key, val);
}

static char *parse_section(char *p, char **sec)
{
    ++p; /* skip [ */
    p = skipspace(p);
    *sec = p;

    while (*p && *p != ']' && *p != '\n')
        p++;
    if (*p != ']') {
        *sec = NULL;
        return p + 1;
    }
    char *end = p;

    while (p > *sec && isspace(*(p - 1)))
        --p;
    *p = '\0';

    return skipline(end + 1);
}

static char *parse_entry(char *p, char **key, char **val)
{
    char *next, *s;
    *key = p;
    while (*p && *p != '=' && *p != '\n')
        p++;

    s = p;
    if (*p == '=') {
        p = skipspace(p + 1);
        *val = p;
        while (*p && *p != '\n')
            p++;
        char *r = p;
        while (r > *val && isspace(*(r - 1)))
            --r;
        *r = '\0';
        next = p + 1;
    } else {
        *val = NULL;
        next = skipline(p + 1);
    }
    while (s > *key && isspace(*(s - 1)))
        --s;
    *s = '\0';
    return next;
}

static struct ini_entry *getentry(struct iniFILE *fp, const char *sec,
                                  const char *key)
{
    for (size_t i = 0; i < fp->nsecs; i++) {
        if (!strcmp(fp->secs[i].sec, sec)) {
            for (size_t j = 0; j < fp->secs[i].nentries; j++) {
                struct ini_entry *entry = &fp->secs[i].entries[j];
                if (entry->key && !strcmp(entry->key, key))
                    return entry;
            }
            break;
        }
    }
    return NULL;
}

int iniparse_parse(struct iniFILE *fp)
{
    if (!fp)
        return -1;
    if (!fp->buf)
        return 0;
    char *p = fp->buf;
    char *sec = NULL, *key = NULL, *val = NULL;

    while (p < fp->buf + fp->bufsz) {
        p = skipspace(p);
        switch (*p) {
        case '\0':
            return 0;
        case '\n': /* blank line or comment */
        case ';':
        case '#':
            p = skipline(p);
            break;
        case '[': /* section */
            p = parse_section(p, &sec);
            break;
        default: /* entry */
            p = parse_entry(p, &key, &val);
            if (put(fp, sec, key, val) == -1)
                return -1;
            break;
        }
    }
    return 0;
}

const char *iniparse_get(struct iniFILE *fp, const char *sec, const char *key)
{
    struct ini_entry *entry = getentry(fp, sec, key);
    return entry ? entry->val : NULL;
}

int iniparse_set(struct iniFILE *fp, const char *sec, const char *key,
                 const char *val)
{
    struct ini_entry *entry = getentry(fp, sec, key);
    if (entry) {
        free((void *)entry->val);
        entry->val = val ? strdup(val) : NULL;
        if (val && !entry->val)
            return -1;
        return 0;
    } else
        return put(fp, (char *)sec, (char *)key, (char *)val);
}

int iniparse_unset(struct iniFILE *fp, const char *sec, const char *key)
{
    /* lazy delete */
    struct ini_entry *entry = getentry(fp, sec, key);
    if (entry) {
        if (entry->val)
            free((void *)entry->val);
        if (entry->key)
            free((void *)entry->key);
        entry->val = NULL;
        entry->key = NULL;
        return 0;
    }
    return -1;
}

int iniparse_fprint(struct iniFILE *fp, FILE *stream)
{
    int nw = 0;
    for (size_t i = 0; i < fp->nsecs; i++) {
        struct ini_sec *sec = &fp->secs[i];
        for (size_t j = 0; j < sec->nentries; j++) {
            struct ini_entry *entry = &sec->entries[j];
            if (entry->key)
                nw += fprintf(stream, "%s.%s=%s\n", sec->sec, entry->key,
                              entry->val ? entry->val : "");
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
    int nw = 0;
    size_t remsz = bufsz;
    for (size_t i = 0; i < fp->nsecs; i++) {
        struct ini_sec *sec = &fp->secs[i];
        for (size_t j = 0; j < sec->nentries; j++) {
            struct ini_entry *entry = &sec->entries[j];
            if (entry->key) {
                int n = snprintf(buf + nw, remsz, "%s.%s=%s\n", sec->sec,
                                 entry->key, entry->val ? entry->val : "");
                nw += n;
                remsz = (size_t)nw < bufsz ? bufsz - nw : 0;
            }
        }
    }
    return nw;
}

int iniparse_write(struct iniFILE *fp)
{
    return iniparse_writeto(fp, fp->filename);
}

int iniparse_writeto(struct iniFILE *fp, const char *filename)
{
    char buf[PATH_MAX];
    snprintf(buf, sizeof(buf), "%s.lock", filename);
    FILE *lockfile = fopen(buf, "w");
    if (!lockfile)
        return -1;

    int nw = 0;
    for (size_t i = 0; i < fp->nsecs; i++) {
        struct ini_sec *sec = &fp->secs[i];
        nw += fprintf(lockfile, "[%s]\n", sec->sec);
        for (size_t j = 0; j < sec->nentries; j++) {
            struct ini_entry *entry = &sec->entries[j];
            if (entry->key)
                nw += fprintf(lockfile, "\t%s=%s\n", entry->key,
                              entry->val ? entry->val : "");
        }
    }
    fclose(lockfile);
    if (rename(buf, filename) == -1) {
        unlink(buf);
        return -1;
    }
    return nw;
}

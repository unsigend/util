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

#ifndef INIPARSE_H
#define INIPARSE_H

#include <stddef.h>
#include <stdio.h>

/* INI file reader and writer with a FILE-like interface.
 *
 * Lines starting with ';' or '#' are comments. Whitespace around section
 * names, keys and values is stripped. Keys before the first [section] header
 * belong to the global section named "". A key without '=' has no value. When
 * a key appears more than once in a section, the last value wins. */

struct iniFILE {
    const char *filename;
    char *buf;    /* file content until parsed */
    size_t bufsz; /* bytes in buf, not counting the '\0' */
    size_t nsecs;
    size_t nsecscap;
    struct ini_sec *secs;
};

struct ini_sec {
    const char *sec; /* section name */
    size_t nentries;
    size_t nentriescap;
    struct ini_entry *entries;
};

struct ini_entry {
    const char *key;
    const char *val; /* NULL for a key without value */
};

#ifdef __cplusplus
extern "C" {
#endif

/* Read a file into a new handle, NULL on error. Call iniparse_parse before
 * looking up keys. */
extern struct iniFILE *iniparse_open(const char *filename);
/* Create an empty handle that will be written to filename, NULL on error. */
extern struct iniFILE *iniparse_create(const char *filename);
/* Open and parse a file in one call, NULL on error. */
extern struct iniFILE *iniparse_load(const char *filename);
extern void iniparse_close(struct iniFILE *fp);
/* Parse the content read by iniparse_open. Return 0 on success, -1 on a
 * malformed section header or allocation failure. */
extern int iniparse_parse(struct iniFILE *fp);

/* Return the value of the key in the section, NULL if the key does not exist
 * or has no value. */
extern const char *iniparse_get(struct iniFILE *fp, const char *sec,
                                const char *key);
/* Return 1 if the key exists in the section, 0 if not. */
extern int iniparse_has(struct iniFILE *fp, const char *sec, const char *key);
/* Add or update a key, creating the section when needed. val may be NULL.
 * Return 0 on success, -1 on error. */
extern int iniparse_set(struct iniFILE *fp, const char *sec, const char *key,
                        const char *val);
/* Remove a key. Return 0 on success, -1 if it does not exist. */
extern int iniparse_unset(struct iniFILE *fp, const char *sec, const char *key);

/* Print every key as section.key=value to a stream or a buffer. Return the
 * number of bytes written, or that would have been written for snprint, -1 on
 * error. */
extern int iniparse_fprint(struct iniFILE *fp, FILE *stream);
extern int iniparse_sprint(struct iniFILE *fp, char *buf);
extern int iniparse_snprint(struct iniFILE *fp, char *buf, size_t bufsz);

/* Write the content as an INI file through a lock file that replaces the
 * target only once everything was written. Return the number of bytes written
 * on success, -1 on error. */
extern int iniparse_write(struct iniFILE *fp);
extern int iniparse_writeto(struct iniFILE *fp, const char *filename);

#ifdef __cplusplus
}
#endif

#endif /* INIPARSE_H */

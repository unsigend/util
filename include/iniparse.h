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
 * a key appears more than once in a section, the last value wins.
 */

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

extern struct iniFILE *iniparse_open(const char *filename);
extern struct iniFILE *iniparse_create(const char *filename);
extern struct iniFILE *iniparse_load(const char *filename);
extern void iniparse_close(struct iniFILE *fp);
extern int iniparse_parse(struct iniFILE *fp);

extern const char *iniparse_get(struct iniFILE *fp, const char *sec,
                                const char *key);
extern int iniparse_has(struct iniFILE *fp, const char *sec, const char *key);
extern int iniparse_set(struct iniFILE *fp, const char *sec, const char *key,
                        const char *val);
extern int iniparse_unset(struct iniFILE *fp, const char *sec, const char *key);

extern int iniparse_fprint(struct iniFILE *fp, FILE *stream);
extern int iniparse_sprint(struct iniFILE *fp, char *buf);
extern int iniparse_snprint(struct iniFILE *fp, char *buf, size_t bufsz);

extern int iniparse_write(struct iniFILE *fp);
extern int iniparse_writeto(struct iniFILE *fp, const char *filename);

#ifdef __cplusplus
}
#endif

#endif /* INIPARSE_H */

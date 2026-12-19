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

#ifndef ARGPARSE_H
#define ARGPARSE_H

#include <stddef.h>
#include <stdio.h>

/* A lightweight command line argument parser, compatible with GNU/POSIX
 * option parsing style.
 *
 *      -f<value> | -f <value> | -abc (bundled BOOL options)
 *      --flag <value> | --flag=<value>
 *      -I./include -I./arch --include=./src (LIST options collect values)
 *
 * Options and positional arguments may be mixed. A lone "-" is a positional
 * argument, and "--" stops option parsing: every following argument is
 * positional. Values are converted and written to the destination pointer of
 * the option. On error argparse_parse returns -1 and argparse_strerror
 * describes it. ARG_IGNORE skips unknown options instead.
 *
 * For LIST options the destination pointer must be initialized to NULL, the
 * parser allocates the list on first use. Lists are freed by argparse_fini. */

#define _OPT_END 0
#define _OPT_INT 1
#define _OPT_STR 2
#define _OPT_BOOL 3
#define _OPT_LONG 4
#define _OPT_DOUBLE 5
#define _OPT_LIST 6
#define _OPT_GROUP 7
#define _OPT_GROUP_END 8

#define OPT_NONE 0x00     /* no argument */
#define OPT_REQUIRED 0x01 /* argument required, error if absent or invalid */
#define OPT_OPTIONAL 0x02 /* argument optional, skipped if absent or invalid   \
                           */

#define ARG_IGNORE 0x01 /* ignore unknown options */

#define ARGPARSE_ERRSZ 256

struct argparse;
struct argparse_opt;

typedef void (*argparse_cb)(struct argparse *, struct argparse_opt *);

struct argparse_opt {
    char sname;        /* short name, '\0' if none */
    const char *lname; /* long name, NULL if none */
    int type;
    void *dest;
    const char *help;
    argparse_cb cb; /* called after the option is parsed */
    int flags;
};

struct argparse_desc {
    const char *prog;    /* program name, used when there are no usages */
    const char *desc;    /* overview printed before the usages */
    const char **usages; /* usage lines */
    size_t nusages;
    const char *epilog; /* text printed after the options */
};

struct argparse_list {
    char **items;
    size_t sz;
    size_t cap;
    struct argparse_list *next; /* lists owned by one context */
};

struct argparse {
    struct argparse_opt *opts;
    struct argparse_desc *desc;
    char errstr[ARGPARSE_ERRSZ];
    struct argparse_list remlist; /* positional arguments */
    struct argparse_list *lists;  /* allocated LIST values */
    int flags;
};

#define OPT_DECL(t, s, l, h, d, f, c)                                          \
    {.sname = s,                                                               \
     .lname = l,                                                               \
     .type = t,                                                                \
     .dest = d,                                                                \
     .help = h,                                                                \
     .cb = c,                                                                  \
     .flags = f}
#define OPT_BOOL(s, l, h, d) OPT_DECL(_OPT_BOOL, s, l, h, d, OPT_NONE, NULL)
#define OPT_INT(s, l, h, d, f) OPT_DECL(_OPT_INT, s, l, h, d, f, NULL)
#define OPT_STR(s, l, h, d, f) OPT_DECL(_OPT_STR, s, l, h, d, f, NULL)
#define OPT_LONG(s, l, h, d, f) OPT_DECL(_OPT_LONG, s, l, h, d, f, NULL)
#define OPT_DOUBLE(s, l, h, d, f) OPT_DECL(_OPT_DOUBLE, s, l, h, d, f, NULL)
#define OPT_LIST(s, l, h, d) OPT_DECL(_OPT_LIST, s, l, h, d, OPT_REQUIRED, NULL)
#define OPT_GROUP(h) OPT_DECL(_OPT_GROUP, '\0', NULL, h, NULL, 0, NULL)
#define OPT_GROUP_END()                                                        \
    OPT_DECL(_OPT_GROUP_END, '\0', NULL, NULL, NULL, 0, NULL)
#define OPT_END() OPT_DECL(_OPT_END, '\0', NULL, NULL, NULL, 0, NULL)
#define OPT_HELP()                                                             \
    OPT_DECL(_OPT_BOOL, 'h', "help", "show this help message", NULL, OPT_NONE, \
             argparse_cb_help)

#define argparse_setflags(ctx, flag) ((ctx)->flags |= (flag))
#define argparse_clrflags(ctx, flag) ((ctx)->flags &= ~(flag))
#define argparse_getremargc(ctx) ((ctx)->remlist.sz)
#define argparse_getremargv(ctx) ((ctx)->remlist.items)
#define argparse_strerror(ctx) ((const char *)(ctx)->errstr)
#define argparse_getlist(list) ((list)->items)
#define argparse_getlistsz(list) ((list)->sz)

#ifdef __cplusplus
extern "C" {
#endif

/* Return 0 on success, -1 on error. */
extern int argparse_init(struct argparse *ctx, struct argparse_opt *opts,
                         struct argparse_desc *desc);

/* Parse the command line arguments without the program name. Return 0 on
 * success, -1 on error with the message in argparse_strerror. */
extern int argparse_parse(struct argparse *ctx, int argc, char **argv);

/* Free the positional arguments and every LIST value. */
extern void argparse_fini(struct argparse *ctx);

/* Print the generated help to stream. */
extern void argparse_help(struct argparse *ctx, FILE *stream);

/* Built-in callback of OPT_HELP: print the help to stdout and exit. */
extern void argparse_cb_help(struct argparse *ctx, struct argparse_opt *opt);

#ifdef __cplusplus
}
#endif

#endif /* ARGPARSE_H */

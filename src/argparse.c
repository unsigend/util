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

#include <errno.h>
#include <limits.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <argparse.h>

#define NITEMS 8
#define GROW_FACTOR 2

#define HELP_WIDTH 80
#define HELP_PAD 2
#define HELP_GAP 2
#define SPECSZ 128

static int set_error(struct argparse *ctx, const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    vsnprintf(ctx->errstr, sizeof(ctx->errstr), fmt, ap);
    va_end(ap);

    return -1;
}

static int list_add(struct argparse_list *list, char *item)
{
    if (list->sz == list->cap) {
        size_t newcap = list->cap ? list->cap * GROW_FACTOR : NITEMS;
        void *p = realloc(list->items, newcap * sizeof(char *));

        if (p == NULL)
            return -1;
        list->items = p;
        list->cap = newcap;
    }

    list->items[list->sz++] = item;

    return 0;
}

/* Append an item to the LIST behind dest, allocating the list on first use. */
static int push(struct argparse *ctx, void *dest, char *item)
{
    struct argparse_list **listp = dest;

    if (*listp == NULL) {
        *listp = calloc(1, sizeof(struct argparse_list));
        if (*listp == NULL)
            return -1;
        (*listp)->next = ctx->lists;
        ctx->lists = *listp;
    }

    return list_add(*listp, item);
}

static struct argparse_opt *find_short(struct argparse *ctx, char name)
{
    for (struct argparse_opt *opt = ctx->opts; opt->type != _OPT_END; opt++) {
        if (opt->sname == name)
            return opt;
    }

    return NULL;
}

static struct argparse_opt *find_long(struct argparse *ctx, const char *name,
                                      size_t len)
{
    for (struct argparse_opt *opt = ctx->opts; opt->type != _OPT_END; opt++) {
        if (opt->lname && strncmp(opt->lname, name, len) == 0 &&
            opt->lname[len] == '\0')
            return opt;
    }

    return NULL;
}

/* Convert arg to type and write it to dest. dest is left untouched when arg is
 * missing, empty or invalid. Return 0 on success, -1 on error. */
static int store_value(void *dest, int type, const char *arg)
{
    char *end;
    long l;
    double d;

    if (arg == NULL || *arg == '\0')
        return -1;

    errno = 0;
    switch (type) {
    case _OPT_STR:
        *(char **)dest = (char *)arg;
        return 0;
    case _OPT_INT:
    case _OPT_LONG:
        l = strtol(arg, &end, 0);
        if (errno || *end != '\0')
            return -1;
        if (type == _OPT_INT) {
            if (l > INT_MAX || l < INT_MIN)
                return -1;
            *(int *)dest = (int)l;
        } else {
            *(long *)dest = l;
        }
        return 0;
    case _OPT_DOUBLE:
        d = strtod(arg, &end);
        if (errno || *end != '\0')
            return -1;
        *(double *)dest = d;
        return 0;
    default:
        return -1;
    }
}

static bool takes_value(const struct argparse_opt *opt)
{
    return opt->dest != NULL && opt->type != _OPT_BOOL;
}

/* Apply the value of an option that takes one. inl is the value attached to
 * the option (-j6, --jobs=6) and next the following argument, either may be
 * NULL. Return how many following arguments were consumed, -1 on error. */
static int take_value(struct argparse *ctx, struct argparse_opt *opt,
                      const char *name, const char *inl, char *next)
{
    const char *val = inl ? inl : next;
    int used = inl == NULL && next != NULL;

    if (opt->type == _OPT_LIST) {
        if (val == NULL)
            return set_error(ctx, "missing value for option: '%s'", name);
        if (push(ctx, opt->dest, (char *)val) == -1)
            return set_error(ctx, "out of memory");
        return used;
    }

    if (store_value(opt->dest, opt->type, val) == 0)
        return used;

    /* an optional value that does not fit is left as the next argument */
    if (!(opt->flags & OPT_REQUIRED))
        return 0;

    return set_error(ctx, "%s value for option: '%s'",
                     val ? "invalid" : "missing", name);
}

/* Parse bundled short options in argv[i], return the next index or -1. */
static int parse_short(struct argparse *ctx, int argc, char **argv, int i)
{
    char name[3] = "-?";
    int used = 0;

    for (const char *s = argv[i] + 1; *s; s++) {
        struct argparse_opt *opt = find_short(ctx, *s);

        if (opt == NULL) {
            if (ctx->flags & ARG_IGNORE)
                continue;
            return set_error(ctx, "unknown option: '-%c'", *s);
        }

        name[1] = *s;
        if (takes_value(opt)) {
            /* the rest of the argument is the value: -j6 */
            const char *inl = s[1] ? s + 1 : NULL;
            char *next = !inl && i + 1 < argc ? argv[i + 1] : NULL;

            used = take_value(ctx, opt, name, inl, next);
            if (used == -1)
                return -1;
            if (inl)
                s += strlen(s) - 1;
        } else if (opt->type == _OPT_BOOL && opt->dest) {
            *(bool *)opt->dest = true;
        }

        if (opt->cb)
            opt->cb(ctx, opt);
    }

    return i + 1 + used;
}

/* Parse the long option in argv[i], return the next index or -1. */
static int parse_long(struct argparse *ctx, int argc, char **argv, int i)
{
    const char *s = argv[i] + 2;
    const char *eq = strchr(s, '=');
    size_t len = eq ? (size_t)(eq - s) : strlen(s);
    struct argparse_opt *opt = find_long(ctx, s, len);
    char name[ARGPARSE_ERRSZ];
    int used = 0;

    if (opt == NULL) {
        if (ctx->flags & ARG_IGNORE)
            return i + 1;
        return set_error(ctx, "unknown option: '--%s'", s);
    }

    snprintf(name, sizeof(name), "--%.*s", (int)len, s);
    if (takes_value(opt)) {
        /* --opt= is an empty value, it never takes the next argument */
        const char *inl = eq && eq[1] ? eq + 1 : NULL;
        char *next = !eq && i + 1 < argc ? argv[i + 1] : NULL;

        used = take_value(ctx, opt, name, inl, next);
        if (used == -1)
            return -1;
    } else if (opt->type == _OPT_BOOL) {
        if (eq)
            return set_error(ctx, "option takes no value: '%s'", name);
        if (opt->dest)
            *(bool *)opt->dest = true;
    }

    if (opt->cb)
        opt->cb(ctx, opt);

    return i + 1 + used;
}

int argparse_init(struct argparse *ctx, struct argparse_opt *opts,
                  struct argparse_desc *desc)
{
    if (ctx == NULL || opts == NULL)
        return -1;

    memset(ctx, 0, sizeof(struct argparse));
    ctx->opts = opts;
    ctx->desc = desc;

    return 0;
}

void argparse_fini(struct argparse *ctx)
{
    struct argparse_list *list, *next;

    if (ctx == NULL)
        return;

    for (list = ctx->lists; list != NULL; list = next) {
        next = list->next;
        free(list->items);
        free(list);
    }
    free(ctx->remlist.items);
    memset(ctx, 0, sizeof(struct argparse));
}

int argparse_parse(struct argparse *ctx, int argc, char **argv)
{
    bool stop = false;
    int i = 0;

    if (ctx == NULL)
        return -1;
    if (argc <= 0 || argv == NULL)
        return 0;

    while (i < argc) {
        const char *arg = argv[i];

        if (stop || arg[0] != '-' || arg[1] == '\0') {
            /* positional argument, including a lone "-" */
            if (list_add(&ctx->remlist, argv[i]) == -1)
                return set_error(ctx, "out of memory");
            i++;
        } else if (strcmp(arg, "--") == 0) {
            stop = true;
            i++;
        } else if (arg[1] == '-') {
            i = parse_long(ctx, argc, argv, i);
        } else {
            i = parse_short(ctx, argc, argv, i);
        }

        if (i == -1)
            return -1;
    }

    return 0;
}

/* Print text word by word starting at column col, wrapping at HELP_WIDTH with
 * continuation lines indented to indent. */
static void print_wrap(FILE *f, const char *text, int col, int indent)
{
    const char *p = text ? text : "";
    bool start = true;

    while (*p) {
        const char *word;
        int len;

        while (*p == ' ')
            p++;
        if (*p == '\0')
            break;

        word = p;
        while (*p && *p != ' ')
            p++;
        len = (int)(p - word);

        if (!start && col + 1 + len > HELP_WIDTH) {
            fprintf(f, "\n%*s", indent, "");
            col = indent;
            start = true;
        }
        if (!start) {
            fputc(' ', f);
            col++;
        }

        fwrite(word, 1, (size_t)len, f);
        col += len;
        start = false;
    }

    fputc('\n', f);
}

static bool is_group(const struct argparse_opt *opt)
{
    return opt->type == _OPT_GROUP || opt->type == _OPT_GROUP_END;
}

static void format_opt(const struct argparse_opt *opt, char *buf, size_t sz)
{
    const char *suffix = opt->type != _OPT_BOOL ? "=<value>" : "";

    if (opt->sname && opt->lname)
        snprintf(buf, sz, "-%c, --%s%s", opt->sname, opt->lname, suffix);
    else if (opt->lname)
        snprintf(buf, sz, "--%s%s", opt->lname, suffix);
    else if (opt->sname)
        snprintf(buf, sz, "-%c%s", opt->sname, *suffix ? " <value>" : "");
    else
        buf[0] = '\0';
}

static void print_options(struct argparse *ctx, FILE *f)
{
    char spec[SPECSZ];
    int width = 0;

    for (struct argparse_opt *opt = ctx->opts; opt->type != _OPT_END; opt++) {
        if (is_group(opt))
            continue;
        format_opt(opt, spec, sizeof(spec));
        if ((int)strlen(spec) > width)
            width = (int)strlen(spec);
    }

    fprintf(f, "OPTIONS:\n\n");
    for (struct argparse_opt *opt = ctx->opts; opt->type != _OPT_END; opt++) {
        if (opt->type == _OPT_GROUP) {
            if (opt->help && *opt->help)
                fprintf(f, "%s:\n", opt->help);
        } else if (opt->type == _OPT_GROUP_END) {
            fputc('\n', f);
        } else {
            format_opt(opt, spec, sizeof(spec));
            fprintf(f, "%*s%-*s%*s", HELP_PAD, "", width, spec, HELP_GAP, "");
            print_wrap(f, opt->help, HELP_PAD + width + HELP_GAP,
                       HELP_PAD + width + HELP_GAP);
        }
    }
}

void argparse_help(struct argparse *ctx, FILE *stream)
{
    struct argparse_desc *desc;

    if (ctx == NULL || stream == NULL)
        return;

    desc = ctx->desc;
    if (desc && desc->desc) {
        fputs("OVERVIEW: ", stream);
        print_wrap(stream, desc->desc, (int)strlen("OVERVIEW: "), 0);
        fputc('\n', stream);
    }

    if (desc && desc->usages && desc->nusages) {
        fprintf(stream, "USAGE: %s\n", desc->usages[0]);
        for (size_t i = 1; i < desc->nusages; i++)
            fprintf(stream, "       %s\n", desc->usages[i]);
        fputc('\n', stream);
    } else if (desc && desc->prog) {
        fprintf(stream, "USAGE: %s [options]\n\n", desc->prog);
    }

    print_options(ctx, stream);

    if (desc && desc->epilog) {
        fputc('\n', stream);
        print_wrap(stream, desc->epilog, 0, 0);
    }
}

void argparse_cb_help(struct argparse *ctx, struct argparse_opt *opt)
{
    (void)opt;

    argparse_help(ctx, stdout);
    exit(EXIT_SUCCESS);
}

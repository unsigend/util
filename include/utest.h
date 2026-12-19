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

#ifndef UTEST_H
#define UTEST_H

/* utest is a small macro-based, multi-threaded unit testing framework. This is
 * the only header a test program needs.
 *
 * Lifecycle:
 *      UTEST_INIT(flags)               initialize, 0 selects UTF_DEFAULT
 *      UTEST_FINI()                    print the summary and release resources,
 *                                      return 0 if no case failed, -1 if not
 *      UTEST_ADDFLAG(flag)             add flags at runtime
 *      UTEST_CLRFLAG(flag)             clear flags at runtime
 *
 * Definition and execution:
 *      UTEST_CASE(name)                define a case
 *      UTEST_SUITE(name)               define a suite
 *      UTEST_RUNCASE(name)             run a case, only inside a suite body
 *      UTEST_ADDSUITE(name)            register a suite
 *      UTEST_RUNSUITE(name)            run one suite by name, return 0 if run
 *                                      or -1 if not found
 *      UTEST_RUNSUITES()               run all suites in order
 *      UTEST_RUNSUITES_THREAD(n)       run all suites on n threads
 *      UTEST_SHOWSUITES()              list the registered suites
 *
 * Assertions, each argument is evaluated exactly once:
 *      EXPECT_TRUE(expr)               EXPECT_FALSE(expr)
 *      EXPECT_NULL(ptr)                EXPECT_NOTNULL(ptr)
 *      EXPECT_<OP>_<TYPE>(actual, expect)
 *
 *      OP:   EQ NE GT GE LT LE
 *      TYPE: PTR INT UINT CHAR UCHAR DOUBLE STR
 */

#include <pthread.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define UT_PASS 0
#define UT_FAIL 1

#define UT_CASE 0
#define UT_SUITE 1

/* stop a case at its first failed assertion */
#define UTF_STOPONASS (1 << 0)
/* skip the remaining cases of a suite after a case fails */
#define UTF_STOPONCASE (1 << 1)
/* stop dispatching new suites after a suite fails */
#define UTF_STOPONSUITE (1 << 2)
#define UTF_SHOWCASE (1 << 10)
#define UTF_SHOWSUITE (1 << 11)
#define UTF_FULLSTYLE (UTF_SHOWCASE | UTF_SHOWSUITE)
#define UTF_BRIEFSTYLE (UTF_SHOWSUITE)
#define UTF_DEFAULT (UTF_STOPONASS | UTF_FULLSTYLE)

struct ut_stats {
    struct timespec start;
    struct timespec end;
    size_t cnpassed;
    size_t cnfailed;
    size_t cnskipped;
    size_t snpassed;
    size_t snfailed;
    size_t snskipped;
};

/* Growable output buffer. Each suite owns one, so suites running on different
 * threads never interleave their output. */
struct utbuf {
    char *buf;
    size_t bufsz;
    size_t bufcap;
};

struct utsuite;
struct utcase;

typedef void (*utcase_func)(struct utcase *);
typedef void (*utsuite_func)(struct utsuite *);

struct utsuite {
    const char *name;  /* suite name */
    utsuite_func func; /* function ptr */
    size_t cntotal;    /* total cases */
    size_t cnpassed;   /* passed cases */
    size_t cnfailed;   /* failed cases */
    size_t cnskipped;  /* skipped cases */
    struct utbuf buf;  /* buffer for suite output */
};

struct utcase {
    const char *name;  /* case name */
    utcase_func func;  /* function ptr */
    int status;        /* case status */
    struct utbuf *buf; /* buffer for case output */
};

struct ut_ctx {
    int flags;              /* context flags */
    atomic_size_t nextsidx; /* next suite index to dispatch */
    atomic_bool stop;       /* stop suite flag */
    size_t snpassed;        /* passed suites */
    size_t snfailed;        /* failed suites */
    size_t snskipped;       /* skipped suites */
    size_t cnpassed;        /* passed cases */
    size_t cnfailed;        /* failed cases */
    size_t cnskipped;       /* skipped cases */
    struct utsuite *suites; /* suites list */
    size_t nsuites;         /* number of suites */
    size_t nsuitescap;      /* capacity of suites list */
    pthread_mutex_t lock;   /* lock for the test context */
    struct timespec tstart; /* start time */
    struct timespec tend;   /* end time */
};

extern struct ut_ctx utest_ctx;

#ifdef __cplusplus
extern "C" {
#endif

extern void utbuf_init(struct utbuf *buf, size_t cap);
extern void utbuf_fini(struct utbuf *buf);
extern void utbuf_flush(struct utbuf *buf, FILE *stream);
extern void utbuf_printb(struct utbuf *buf, int type, const char *name);
extern void utbuf_printe(struct utbuf *buf, int type, const char *name,
                         int stat);
extern void utbuf_printstats(struct utbuf *buf, struct ut_stats *stats);
extern void utbuf_printassert(struct utbuf *buf, int line, const char *file,
                              const char *fmt, ...);

extern void ut_init(int flags);
extern int ut_fini(void);
extern void ut_addsuite(const char *name, utsuite_func func);
extern void ut_runcase(struct utsuite *suite, const char *name,
                       utcase_func func);
extern int ut_runsuite(const char *name);
extern void ut_runsuites(void);
extern void ut_runsuites_th(int nthreads);
extern void ut_showsuites(void);

#ifdef __cplusplus
}
#endif

#define UT_CONCAT_(x, y) x##y
#define UT_CONCAT(x, y) UT_CONCAT_(x, y)
#define UT_CASE_NAME(name) UT_CONCAT(ut_case_, name)
#define UT_SUITE_NAME(name) UT_CONCAT(ut_suite_, name)

#define UTEST_INIT(flags) ut_init(flags)
#define UTEST_FINI() ut_fini()

#define UTEST_ADDFLAG(flag) (utest_ctx.flags |= (flag))
#define UTEST_CLRFLAG(flag) (utest_ctx.flags &= ~(flag))

#define UTEST_CASE(name) static void UT_CASE_NAME(name)(struct utcase * cas)
#define UTEST_SUITE(name) void UT_SUITE_NAME(name)(struct utsuite * suite)

#define UTEST_RUNCASE(name) ut_runcase(suite, #name, UT_CASE_NAME(name))
#define UTEST_ADDSUITE(name) ut_addsuite(#name, UT_SUITE_NAME(name))
#define UTEST_RUNSUITE(name) ut_runsuite(name)
#define UTEST_RUNSUITES() ut_runsuites()
#define UTEST_RUNSUITES_THREAD(nthreads) ut_runsuites_th(nthreads)
#define UTEST_SHOWSUITES() ut_showsuites()

/* Mark the current case failed and log the message. With UTF_STOPONASS the
 * rest of the case is skipped. */
#define UT_ASSERT(expr, fmt, ...)                                              \
    do {                                                                       \
        if (!(expr)) {                                                         \
            (cas)->status = UT_FAIL;                                           \
            utbuf_printassert((cas)->buf, __LINE__, __FILE__,                  \
                              fmt, ##__VA_ARGS__);                             \
            if (utest_ctx.flags & UTF_STOPONASS)                               \
                return;                                                        \
        }                                                                      \
    } while (0)

/* Compare two values converted to type, print the actual value with fmt
 * after converting it to ptype. */
#define UT_EXPECT_CMP(type, ptype, fmt, op, actual, expect)                    \
    do {                                                                       \
        type ut_actual_ = (type)(actual);                                      \
        type ut_expect_ = (type)(expect);                                      \
                                                                               \
        UT_ASSERT(ut_actual_ op ut_expect_,                                    \
                  "expect " #actual " " #op " " #expect ", actual was " fmt,   \
                  (ptype)ut_actual_);                                          \
    } while (0)

/* NULL strings never compare equal, or unequal, to anything. */
#define UT_EXPECT_STR(op, actual, expect)                                      \
    do {                                                                       \
        const char *ut_actual_ = (actual);                                     \
        const char *ut_expect_ = (expect);                                     \
                                                                               \
        UT_ASSERT(ut_actual_ && ut_expect_ &&                                  \
                      strcmp(ut_actual_, ut_expect_) op 0,                     \
                  "expect " #actual " " #op " " #expect ", actual was %s%s%s", \
                  ut_actual_ ? "\"" : "", ut_actual_ ? ut_actual_ : "NULL",    \
                  ut_actual_ ? "\"" : "");                                     \
    } while (0)

#define UT_EXPECT_PTR(op, a, e) UT_EXPECT_CMP(uintptr_t, void *, "%p", op, a, e)
#define UT_EXPECT_INT(op, a, e)                                                \
    UT_EXPECT_CMP(int64_t, long long, "%lld", op, a, e)
#define UT_EXPECT_UINT(op, a, e)                                               \
    UT_EXPECT_CMP(uint64_t, unsigned long long, "%llu", op, a, e)
#define UT_EXPECT_CHAR(op, a, e) UT_EXPECT_CMP(char, int, "'%c'", op, a, e)
#define UT_EXPECT_UCHAR(op, a, e)                                              \
    UT_EXPECT_CMP(unsigned char, int, "'%c'", op, a, e)
#define UT_EXPECT_DOUBLE(op, a, e) UT_EXPECT_CMP(double, double, "%g", op, a, e)

/* boolean */
#define EXPECT_TRUE(expr)                                                      \
    UT_ASSERT((expr), "expect " #expr " was true, actual was false")
#define EXPECT_FALSE(expr)                                                     \
    UT_ASSERT(!(expr), "expect " #expr " was false, actual was true")

/* pointer */
#define EXPECT_NULL(ptr)                                                       \
    UT_ASSERT((uintptr_t)(ptr) == (uintptr_t)NULL,                             \
              "expect " #ptr " was NULL, actual was not NULL")
#define EXPECT_NOTNULL(ptr)                                                    \
    UT_ASSERT((uintptr_t)(ptr) != (uintptr_t)NULL,                             \
              "expect " #ptr " was not NULL, actual was NULL")
#define EXPECT_EQ_PTR(actual, expect) UT_EXPECT_PTR(==, actual, expect)
#define EXPECT_NE_PTR(actual, expect) UT_EXPECT_PTR(!=, actual, expect)
#define EXPECT_GT_PTR(actual, expect) UT_EXPECT_PTR(>, actual, expect)
#define EXPECT_GE_PTR(actual, expect) UT_EXPECT_PTR(>=, actual, expect)
#define EXPECT_LT_PTR(actual, expect) UT_EXPECT_PTR(<, actual, expect)
#define EXPECT_LE_PTR(actual, expect) UT_EXPECT_PTR(<=, actual, expect)

/* integer */
#define EXPECT_EQ_INT(actual, expect) UT_EXPECT_INT(==, actual, expect)
#define EXPECT_NE_INT(actual, expect) UT_EXPECT_INT(!=, actual, expect)
#define EXPECT_GT_INT(actual, expect) UT_EXPECT_INT(>, actual, expect)
#define EXPECT_GE_INT(actual, expect) UT_EXPECT_INT(>=, actual, expect)
#define EXPECT_LT_INT(actual, expect) UT_EXPECT_INT(<, actual, expect)
#define EXPECT_LE_INT(actual, expect) UT_EXPECT_INT(<=, actual, expect)

/* unsigned integer */
#define EXPECT_EQ_UINT(actual, expect) UT_EXPECT_UINT(==, actual, expect)
#define EXPECT_NE_UINT(actual, expect) UT_EXPECT_UINT(!=, actual, expect)
#define EXPECT_GT_UINT(actual, expect) UT_EXPECT_UINT(>, actual, expect)
#define EXPECT_GE_UINT(actual, expect) UT_EXPECT_UINT(>=, actual, expect)
#define EXPECT_LT_UINT(actual, expect) UT_EXPECT_UINT(<, actual, expect)
#define EXPECT_LE_UINT(actual, expect) UT_EXPECT_UINT(<=, actual, expect)

/* character */
#define EXPECT_EQ_CHAR(actual, expect) UT_EXPECT_CHAR(==, actual, expect)
#define EXPECT_NE_CHAR(actual, expect) UT_EXPECT_CHAR(!=, actual, expect)
#define EXPECT_GT_CHAR(actual, expect) UT_EXPECT_CHAR(>, actual, expect)
#define EXPECT_GE_CHAR(actual, expect) UT_EXPECT_CHAR(>=, actual, expect)
#define EXPECT_LT_CHAR(actual, expect) UT_EXPECT_CHAR(<, actual, expect)
#define EXPECT_LE_CHAR(actual, expect) UT_EXPECT_CHAR(<=, actual, expect)

/* unsigned character */
#define EXPECT_EQ_UCHAR(actual, expect) UT_EXPECT_UCHAR(==, actual, expect)
#define EXPECT_NE_UCHAR(actual, expect) UT_EXPECT_UCHAR(!=, actual, expect)
#define EXPECT_GT_UCHAR(actual, expect) UT_EXPECT_UCHAR(>, actual, expect)
#define EXPECT_GE_UCHAR(actual, expect) UT_EXPECT_UCHAR(>=, actual, expect)
#define EXPECT_LT_UCHAR(actual, expect) UT_EXPECT_UCHAR(<, actual, expect)
#define EXPECT_LE_UCHAR(actual, expect) UT_EXPECT_UCHAR(<=, actual, expect)

/* double */
#define EXPECT_EQ_DOUBLE(actual, expect) UT_EXPECT_DOUBLE(==, actual, expect)
#define EXPECT_NE_DOUBLE(actual, expect) UT_EXPECT_DOUBLE(!=, actual, expect)
#define EXPECT_GT_DOUBLE(actual, expect) UT_EXPECT_DOUBLE(>, actual, expect)
#define EXPECT_GE_DOUBLE(actual, expect) UT_EXPECT_DOUBLE(>=, actual, expect)
#define EXPECT_LT_DOUBLE(actual, expect) UT_EXPECT_DOUBLE(<, actual, expect)
#define EXPECT_LE_DOUBLE(actual, expect) UT_EXPECT_DOUBLE(<=, actual, expect)

/* string */
#define EXPECT_EQ_STR(actual, expect) UT_EXPECT_STR(==, actual, expect)
#define EXPECT_NE_STR(actual, expect) UT_EXPECT_STR(!=, actual, expect)
#define EXPECT_GT_STR(actual, expect) UT_EXPECT_STR(>, actual, expect)
#define EXPECT_GE_STR(actual, expect) UT_EXPECT_STR(>=, actual, expect)
#define EXPECT_LT_STR(actual, expect) UT_EXPECT_STR(<, actual, expect)
#define EXPECT_LE_STR(actual, expect) UT_EXPECT_STR(<=, actual, expect)

#endif /* UTEST_H */

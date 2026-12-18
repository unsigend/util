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

/* Utest is a simple macro-based multi-threaded unit testing framework. This is
   the only public API header needed. */

#define UTEST_INIT(flags)
#define UTEST_FINI()

#define UTEST_ADDFLAG(flag)
#define UTEST_CLRFLAG(flag)

#define UTEST_CASE(name)
#define UTEST_SUITE(name)

#define UTEST_RUNCASE(name)  /* run a test case */
#define UTEST_ADDSUITE(name) /* add a test suite */
#define UTEST_RUNSUITE(                                                        \
    name) /* run a test suite. Return 0 if successful, -1 if not found */
#define UTEST_RUNSUITES() /* run all test suites */
#define UTEST_RUNSUITES_THREAD(                                                \
    nthreads)              /* run all test suites parallel with nthreads */
#define UTEST_SHOWSUITES() /* show all test suites */

/* boolean */
#define EXPECT_TRUE(expr)
#define EXPECT_FALSE(expr)

/* pointer */
#define EXPECT_NULL(ptr)
#define EXPECT_NOTNULL(ptr)
#define EXPECT_EQ_PTR(actual, expect)
#define EXPECT_NE_PTR(actual, expect)
#define EXPECT_GT_PTR(actual, expect)
#define EXPECT_GE_PTR(actual, expect)
#define EXPECT_LT_PTR(actual, expect)
#define EXPECT_LE_PTR(actual, expect)

/* integer */
#define EXPECT_EQ_INT(actual, expect)
#define EXPECT_NE_INT(actual, expect)
#define EXPECT_GT_INT(actual, expect)
#define EXPECT_GE_INT(actual, expect)
#define EXPECT_LT_INT(actual, expect)
#define EXPECT_LE_INT(actual, expect)

/* unsigned integer */
#define EXPECT_EQ_UINT(actual, expect)
#define EXPECT_NE_UINT(actual, expect)
#define EXPECT_GT_UINT(actual, expect)
#define EXPECT_GE_UINT(actual, expect)
#define EXPECT_LT_UINT(actual, expect)
#define EXPECT_LE_UINT(actual, expect)

/* character */
#define EXPECT_EQ_CHAR(actual, expect)
#define EXPECT_NE_CHAR(actual, expect)
#define EXPECT_GT_CHAR(actual, expect)
#define EXPECT_GE_CHAR(actual, expect)
#define EXPECT_LT_CHAR(actual, expect)
#define EXPECT_LE_CHAR(actual, expect)

/* unsigned character */
#define EXPECT_EQ_UCHAR(actual, expect)
#define EXPECT_NE_UCHAR(actual, expect)
#define EXPECT_GT_UCHAR(actual, expect)
#define EXPECT_GE_UCHAR(actual, expect)
#define EXPECT_LT_UCHAR(actual, expect)
#define EXPECT_LE_UCHAR(actual, expect)

/* double */
#define EXPECT_EQ_DOUBLE(actual, expect)
#define EXPECT_NE_DOUBLE(actual, expect)
#define EXPECT_GT_DOUBLE(actual, expect)
#define EXPECT_GE_DOUBLE(actual, expect)
#define EXPECT_LT_DOUBLE(actual, expect)
#define EXPECT_LE_DOUBLE(actual, expect)

/* string */
#define EXPECT_EQ_STR(actual, expect)
#define EXPECT_NE_STR(actual, expect)
#define EXPECT_GT_STR(actual, expect)
#define EXPECT_GE_STR(actual, expect)
#define EXPECT_LT_STR(actual, expect)
#define EXPECT_LE_STR(actual, expect)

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

#define UTF_STOPONASS                                                          \
    (1 << 0) /* stop on assertion failure in a case, skip the rest of the      \
                tests in a case */
#define UTF_STOPONCASE                                                         \
    (1 << 1) /* stop on case failure, skip the rest of the cases in a suite */
#define UTF_STOPONSUITE                                                        \
    (1 << 2) /* stop on suite failure, skip the rest of the suites in list     \
              */
#define UTF_SHOWCASE (1 << 10)                       /* show case */
#define UTF_SHOWSUITE (1 << 11)                      /* show suite */
#define UTF_FULLSTYLE (UTF_SHOWCASE | UTF_SHOWSUITE) /* full style */
#define UTF_BRIEFSTYLE (UTF_SHOWSUITE)               /* brief style */
#define UTF_DEFAULT (UTF_STOPONASS | UTF_FULLSTYLE)  /* default flags */

/* This file is used to manage context unaware output buffer, the operations
   based on the buffer and has no context related to the core. */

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

struct utbuf {
    char *buf;
    size_t bufsz;
    size_t bufcap;
};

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

#ifdef __cplusplus
}
#endif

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

#define _CONCAT(x, y) x##y
#define CONCAT(x, y) _CONCAT(x, y)
#define CASEPREFIX __utest_case_
#define SUITEPREFIX __utest_suite_

#undef UTEST_INIT
#undef UTEST_FINI

#undef UTEST_ADDFLAG
#undef UTEST_CLRFLAG

#undef UTEST_CASE
#undef UTEST_SUITE

#undef UTEST_RUNCASE
#undef UTEST_ADDSUITE
#undef UTEST_RUNSUITE
#undef UTEST_RUNSUITES
#undef UTEST_RUNSUITES_THREAD
#undef UTEST_SHOWSUITES

#undef EXPECT_TRUE
#undef EXPECT_FALSE

#undef EXPECT_NULL
#undef EXPECT_NOTNULL
#undef EXPECT_EQ_PTR
#undef EXPECT_NE_PTR
#undef EXPECT_GT_PTR
#undef EXPECT_GE_PTR
#undef EXPECT_LT_PTR
#undef EXPECT_LE_PTR

#undef EXPECT_EQ_INT
#undef EXPECT_NE_INT
#undef EXPECT_GT_INT
#undef EXPECT_GE_INT
#undef EXPECT_LT_INT
#undef EXPECT_LE_INT

#undef EXPECT_EQ_UINT
#undef EXPECT_NE_UINT
#undef EXPECT_GT_UINT
#undef EXPECT_GE_UINT
#undef EXPECT_LT_UINT
#undef EXPECT_LE_UINT

#undef EXPECT_EQ_CHAR
#undef EXPECT_NE_CHAR
#undef EXPECT_GT_CHAR
#undef EXPECT_GE_CHAR
#undef EXPECT_LT_CHAR
#undef EXPECT_LE_CHAR

#undef EXPECT_EQ_UCHAR
#undef EXPECT_NE_UCHAR
#undef EXPECT_GT_UCHAR
#undef EXPECT_GE_UCHAR
#undef EXPECT_LT_UCHAR
#undef EXPECT_LE_UCHAR

#undef EXPECT_EQ_DOUBLE
#undef EXPECT_NE_DOUBLE
#undef EXPECT_GT_DOUBLE
#undef EXPECT_GE_DOUBLE
#undef EXPECT_LT_DOUBLE
#undef EXPECT_LE_DOUBLE

#undef EXPECT_EQ_STR
#undef EXPECT_NE_STR
#undef EXPECT_GT_STR
#undef EXPECT_GE_STR
#undef EXPECT_LT_STR
#undef EXPECT_LE_STR

extern struct ut_ctx utest_ctx;

#ifdef __cplusplus
extern "C" {
#endif

extern void ut_init(int flags);
extern void ut_fini(void);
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

#define UTEST_INIT(flags) ut_init(flags)
#define UTEST_FINI() ut_fini()

#define UTEST_ADDFLAG(flag) utest_ctx.flags |= (flag)
#define UTEST_CLRFLAG(flag) utest_ctx.flags &= ~(flag)

#define UTEST_CASE(name)                                                       \
    static void CONCAT(CASEPREFIX, name)(struct utcase * cas)
#define UTEST_SUITE(name) void CONCAT(SUITEPREFIX, name)(struct utsuite * suite)

#define UTEST_RUNCASE(name) ut_runcase(suite, #name, CONCAT(CASEPREFIX, name))
#define UTEST_ADDSUITE(name) ut_addsuite(#name, CONCAT(SUITEPREFIX, name))
#define UTEST_RUNSUITE(name) ut_runsuite(name)
#define UTEST_RUNSUITES() ut_runsuites()
#define UTEST_RUNSUITES_THREAD(nthreads) ut_runsuites_th(nthreads)
#define UTEST_SHOWSUITES() ut_showsuites()

#define _UTASSERT(expr, fmt, ...)                                              \
    do {                                                                       \
        if (!(expr)) {                                                         \
            (cas)->status = UT_FAIL;                                           \
            utbuf_printassert((cas)->buf, __LINE__, __FILE__, fmt,             \
                              ##__VA_ARGS__);                                  \
            if (utest_ctx.flags & UTF_STOPONASS)                               \
                return;                                                        \
        }                                                                      \
    } while (0)

/* boolean */
#define EXPECT_TRUE(expr)                                                      \
    _UTASSERT((expr), "expect " #expr " was true, actual was false");
#define EXPECT_FALSE(expr)                                                     \
    _UTASSERT(!(expr), "expect " #expr " was false, actual was true");

/* pointer */
#define EXPECT_NULL(ptr)                                                       \
    _UTASSERT(((uintptr_t)(ptr)) == (uintptr_t)NULL,                           \
              "expect " #ptr " was NULL, actual was not NULL");
#define EXPECT_NOTNULL(ptr)                                                    \
    _UTASSERT(((uintptr_t)(ptr)) != (uintptr_t)NULL,                           \
              "expect " #ptr " was not NULL, actual was NULL");
#define EXPECT_EQ_PTR(actual, expect)                                          \
    _UTASSERT(((uintptr_t)(actual)) == ((uintptr_t)(expect)),                  \
              "expect " #actual " == " #expect ", actual was %p", (actual));
#define EXPECT_NE_PTR(actual, expect)                                          \
    _UTASSERT(((uintptr_t)(actual)) != ((uintptr_t)(expect)),                  \
              "expect " #actual " != " #expect ", actual was %p", (actual));
#define EXPECT_GT_PTR(actual, expect)                                          \
    _UTASSERT(((uintptr_t)(actual)) > ((uintptr_t)(expect)),                   \
              "expect " #actual " > " #expect ", actual was %p", (actual));
#define EXPECT_GE_PTR(actual, expect)                                          \
    _UTASSERT(((uintptr_t)(actual)) >= ((uintptr_t)(expect)),                  \
              "expect " #actual " >= " #expect ", actual was %p", (actual));
#define EXPECT_LT_PTR(actual, expect)                                          \
    _UTASSERT(((uintptr_t)(actual)) < ((uintptr_t)(expect)),                   \
              "expect " #actual " < " #expect ", actual was %p", (actual));
#define EXPECT_LE_PTR(actual, expect)                                          \
    _UTASSERT(((uintptr_t)(actual)) <= ((uintptr_t)(expect)),                  \
              "expect " #actual " <= " #expect ", actual was %p", (actual));

/* integer */
#define EXPECT_EQ_INT(actual, expect)                                          \
    _UTASSERT(((int64_t)(actual)) == ((int64_t)(expect)),                      \
              "expect " #actual " == " #expect ", actual was %lld",            \
              (int64_t)(actual));
#define EXPECT_NE_INT(actual, expect)                                          \
    _UTASSERT(((int64_t)(actual)) != ((int64_t)(expect)),                      \
              "expect " #actual " != " #expect ", actual was %lld",            \
              (int64_t)(actual));
#define EXPECT_GT_INT(actual, expect)                                          \
    _UTASSERT(((int64_t)(actual)) > ((int64_t)(expect)),                       \
              "expect " #actual " > " #expect ", actual was %lld",             \
              (int64_t)(actual));
#define EXPECT_GE_INT(actual, expect)                                          \
    _UTASSERT(((int64_t)(actual)) >= ((int64_t)(expect)),                      \
              "expect " #actual " >= " #expect ", actual was %lld",            \
              (int64_t)(actual));
#define EXPECT_LT_INT(actual, expect)                                          \
    _UTASSERT(((int64_t)(actual)) < ((int64_t)(expect)),                       \
              "expect " #actual " < " #expect ", actual was %lld",             \
              (int64_t)(actual));
#define EXPECT_LE_INT(actual, expect)                                          \
    _UTASSERT(((int64_t)(actual)) <= ((int64_t)(expect)),                      \
              "expect " #actual " <= " #expect ", actual was %lld",            \
              (int64_t)(actual));

/* unsigned integer */
#define EXPECT_EQ_UINT(actual, expect)                                         \
    _UTASSERT(((uint64_t)(actual)) == ((uint64_t)(expect)),                    \
              "expect " #actual " == " #expect ", actual was %llu",            \
              (uint64_t)(actual));
#define EXPECT_NE_UINT(actual, expect)                                         \
    _UTASSERT(((uint64_t)(actual)) != ((uint64_t)(expect)),                    \
              "expect " #actual " != " #expect ", actual was %llu",            \
              (uint64_t)(actual));
#define EXPECT_GT_UINT(actual, expect)                                         \
    _UTASSERT(((uint64_t)(actual)) > ((uint64_t)(expect)),                     \
              "expect " #actual " > " #expect ", actual was %llu",             \
              (uint64_t)(actual));
#define EXPECT_GE_UINT(actual, expect)                                         \
    _UTASSERT(((uint64_t)(actual)) >= ((uint64_t)(expect)),                    \
              "expect " #actual " >= " #expect ", actual was %llu",            \
              (uint64_t)(actual));
#define EXPECT_LT_UINT(actual, expect)                                         \
    _UTASSERT(((uint64_t)(actual)) < ((uint64_t)(expect)),                     \
              "expect " #actual " < " #expect ", actual was %llu",             \
              (uint64_t)(actual));
#define EXPECT_LE_UINT(actual, expect)                                         \
    _UTASSERT(((uint64_t)(actual)) <= ((uint64_t)(expect)),                    \
              "expect " #actual " <= " #expect ", actual was %llu",            \
              (uint64_t)(actual));

/* character */
#define EXPECT_EQ_CHAR(actual, expect)                                         \
    _UTASSERT(((char)(actual)) == ((char)(expect)),                            \
              "expect " #actual " == " #expect ", actual was '%c'",            \
              (char)(actual));
#define EXPECT_NE_CHAR(actual, expect)                                         \
    _UTASSERT(((char)(actual)) != ((char)(expect)),                            \
              "expect " #actual " != " #expect ", actual was '%c'",            \
              (char)(actual));
#define EXPECT_GT_CHAR(actual, expect)                                         \
    _UTASSERT(((char)(actual)) > ((char)(expect)),                             \
              "expect " #actual " > " #expect ", actual was '%c'",             \
              (char)(actual));
#define EXPECT_GE_CHAR(actual, expect)                                         \
    _UTASSERT(((char)(actual)) >= ((char)(expect)),                            \
              "expect " #actual " >= " #expect ", actual was '%c'",            \
              (char)(actual));
#define EXPECT_LT_CHAR(actual, expect)                                         \
    _UTASSERT(((char)(actual)) < ((char)(expect)),                             \
              "expect " #actual " < " #expect ", actual was '%c'",             \
              (char)(actual));
#define EXPECT_LE_CHAR(actual, expect)                                         \
    _UTASSERT(((char)(actual)) <= ((char)(expect)),                            \
              "expect " #actual " <= " #expect ", actual was '%c'",            \
              (char)(actual));

/* unsigned character */
#define EXPECT_EQ_UCHAR(actual, expect)                                        \
    _UTASSERT(((unsigned char)(actual)) == ((unsigned char)(expect)),          \
              "expect " #actual " == " #expect ", actual was '%c'",            \
              (unsigned char)(actual));
#define EXPECT_NE_UCHAR(actual, expect)                                        \
    _UTASSERT(((unsigned char)(actual)) != ((unsigned char)(expect)),          \
              "expect " #actual " != " #expect ", actual was '%c'",            \
              (unsigned char)(actual));
#define EXPECT_GT_UCHAR(actual, expect)                                        \
    _UTASSERT(((unsigned char)(actual)) > ((unsigned char)(expect)),           \
              "expect " #actual " > " #expect ", actual was '%c'",             \
              (unsigned char)(actual));
#define EXPECT_GE_UCHAR(actual, expect)                                        \
    _UTASSERT(((unsigned char)(actual)) >= ((unsigned char)(expect)),          \
              "expect " #actual " >= " #expect ", actual was '%c'",            \
              (unsigned char)(actual));
#define EXPECT_LT_UCHAR(actual, expect)                                        \
    _UTASSERT(((unsigned char)(actual)) < ((unsigned char)(expect)),           \
              "expect " #actual " < " #expect ", actual was '%c'",             \
              (unsigned char)(actual));
#define EXPECT_LE_UCHAR(actual, expect)                                        \
    _UTASSERT(((unsigned char)(actual)) <= ((unsigned char)(expect)),          \
              "expect " #actual " <= " #expect ", actual was '%c'",            \
              (unsigned char)(actual));

/* double */
#define EXPECT_EQ_DOUBLE(actual, expect)                                       \
    _UTASSERT(((double)(actual)) == ((double)(expect)),                        \
              "expect " #actual " == " #expect ", actual was %f",              \
              (double)(actual));
#define EXPECT_NE_DOUBLE(actual, expect)                                       \
    _UTASSERT(((double)(actual)) != ((double)(expect)),                        \
              "expect " #actual " != " #expect ", actual was %f",              \
              (double)(actual));
#define EXPECT_GT_DOUBLE(actual, expect)                                       \
    _UTASSERT(((double)(actual)) > ((double)(expect)),                         \
              "expect " #actual " > " #expect ", actual was %f",               \
              (double)(actual));
#define EXPECT_GE_DOUBLE(actual, expect)                                       \
    _UTASSERT(((double)(actual)) >= ((double)(expect)),                        \
              "expect " #actual " >= " #expect ", actual was %f",              \
              (double)(actual));
#define EXPECT_LT_DOUBLE(actual, expect)                                       \
    _UTASSERT(((double)(actual)) < ((double)(expect)),                         \
              "expect " #actual " < " #expect ", actual was %f",               \
              (double)(actual));
#define EXPECT_LE_DOUBLE(actual, expect)                                       \
    _UTASSERT(((double)(actual)) <= ((double)(expect)),                        \
              "expect " #actual " <= " #expect ", actual was %f",              \
              (double)(actual));

/* string */
#define EXPECT_EQ_STR(actual, expect)                                          \
    _UTASSERT((actual) && strcmp((actual), (expect)) == 0,                     \
              "expect " #actual " == " #expect ", actual was %c%s%c",          \
              (actual) ? '\"' : '\0', (actual) ? (actual) : "NULL",            \
              (actual) ? '\"' : '\0');
#define EXPECT_NE_STR(actual, expect)                                          \
    _UTASSERT((actual) && strcmp((actual), (expect)) != 0,                     \
              "expect " #actual " != " #expect ", actual was %c%s%c",          \
              (actual) ? '\"' : '\0', (actual) ? (actual) : "NULL",            \
              (actual) ? '\"' : '\0');
#define EXPECT_GT_STR(actual, expect)                                          \
    _UTASSERT((actual) && strcmp((actual), (expect)) > 0,                      \
              "expect " #actual " > " #expect ", actual was %c%s%c",           \
              (actual) ? '\"' : '\0', (actual) ? (actual) : "NULL",            \
              (actual) ? '\"' : '\0');
#define EXPECT_GE_STR(actual, expect)                                          \
    _UTASSERT((actual) && strcmp((actual), (expect)) >= 0,                     \
              "expect " #actual " >= " #expect ", actual was %c%s%c",          \
              (actual) ? '\"' : '\0', (actual) ? (actual) : "NULL",            \
              (actual) ? '\"' : '\0');
#define EXPECT_LT_STR(actual, expect)                                          \
    _UTASSERT((actual) && strcmp((actual), (expect)) < 0,                      \
              "expect " #actual " < " #expect ", actual was %c%s%c",           \
              (actual) ? '\"' : '\0', (actual) ? (actual) : "NULL",            \
              (actual) ? '\"' : '\0');
#define EXPECT_LE_STR(actual, expect)                                          \
    _UTASSERT((actual) && strcmp((actual), (expect)) <= 0,                     \
              "expect " #actual " <= " #expect ", actual was %c%s%c",          \
              (actual) ? '\"' : '\0', (actual) ? (actual) : "NULL",            \
              (actual) ? '\"' : '\0');

#endif

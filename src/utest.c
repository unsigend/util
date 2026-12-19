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
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include <utest.h>

#define NSUITES 16
#define GROW_FACTOR 2
#define BUFSZ 1024
#define TTY_WIDTH 80

#define COLGREEN "\033[32m"
#define COLRED "\033[31m"
#define COLCYAN "\033[36m"
#define COLRESET "\033[0m"

#define MAX(a, b) ((a) > (b) ? (a) : (b))

struct ut_ctx utest_ctx;

/* colored output only when stdout is a terminal and NO_COLOR is not set */
static bool use_color;

static void die(const char *msg)
{
    fprintf(stderr, "utest: %s\n", msg);
    exit(EXIT_FAILURE);
}

/* pthread functions return the error code instead of setting errno */
static void check(int err)
{
    if (err)
        die(strerror(err));
}

static void lock(void) { check(pthread_mutex_lock(&utest_ctx.lock)); }

static void unlock(void) { check(pthread_mutex_unlock(&utest_ctx.lock)); }

static const char *color(const char *code) { return use_color ? code : ""; }

static double elapsed_ms(const struct timespec *start,
                         const struct timespec *end)
{
    return (end->tv_sec - start->tv_sec) * 1000.0 +
           (end->tv_nsec - start->tv_nsec) / 1000000.0;
}

void ut_init(int flags)
{
    memset(&utest_ctx, 0, sizeof(utest_ctx));
    atomic_init(&utest_ctx.stop, false);
    atomic_init(&utest_ctx.nextsidx, 0);

    utest_ctx.flags = flags ? flags : UTF_DEFAULT;
    use_color = isatty(STDOUT_FILENO) && !getenv("NO_COLOR");

    clock_gettime(CLOCK_MONOTONIC, &utest_ctx.tstart);
    check(pthread_mutex_init(&utest_ctx.lock, NULL));
}

int ut_fini(void)
{
    struct utbuf buf;
    struct ut_stats stats;
    int ret;

    clock_gettime(CLOCK_MONOTONIC, &utest_ctx.tend);
    stats = (struct ut_stats){
        .start = utest_ctx.tstart,
        .end = utest_ctx.tend,
        .cnpassed = utest_ctx.cnpassed,
        .cnfailed = utest_ctx.cnfailed,
        .cnskipped = utest_ctx.cnskipped,
        .snpassed = utest_ctx.snpassed,
        .snfailed = utest_ctx.snfailed,
        .snskipped = utest_ctx.snskipped,
    };

    utbuf_init(&buf, BUFSZ);
    utbuf_printstats(&buf, &stats);
    utbuf_flush(&buf, stdout);
    utbuf_fini(&buf);

    for (size_t i = 0; i < utest_ctx.nsuites; i++)
        utbuf_fini(&utest_ctx.suites[i].buf);
    free(utest_ctx.suites);
    check(pthread_mutex_destroy(&utest_ctx.lock));

    ret = (utest_ctx.cnfailed || utest_ctx.snfailed) ? -1 : 0;
    memset(&utest_ctx, 0, sizeof(utest_ctx));

    return ret;
}

void ut_addsuite(const char *name, utsuite_func func)
{
    struct utsuite *suite;

    if (name == NULL || func == NULL)
        die("invalid suite");

    if (utest_ctx.nsuites == utest_ctx.nsuitescap) {
        size_t newcap = MAX(utest_ctx.nsuitescap * GROW_FACTOR, NSUITES);
        void *p = realloc(utest_ctx.suites, newcap * sizeof(struct utsuite));

        if (p == NULL)
            die(strerror(ENOMEM));
        utest_ctx.suites = p;
        utest_ctx.nsuitescap = newcap;
    }

    suite = &utest_ctx.suites[utest_ctx.nsuites++];
    memset(suite, 0, sizeof(*suite));
    suite->name = name;
    suite->func = func;
    utbuf_init(&suite->buf, BUFSZ);
}

void ut_runcase(struct utsuite *suite, const char *name, utcase_func func)
{
    struct utcase cas = {
        .name = name,
        .func = func,
        .status = UT_PASS,
        .buf = &suite->buf,
    };

    suite->cntotal++;

    if ((utest_ctx.flags & UTF_STOPONCASE) && suite->cnfailed) {
        suite->cnskipped++;
        return;
    }

    if (utest_ctx.flags & UTF_SHOWCASE)
        utbuf_printb(cas.buf, UT_CASE, name);

    func(&cas);

    if ((utest_ctx.flags & UTF_SHOWCASE) || cas.status == UT_FAIL)
        utbuf_printe(cas.buf, UT_CASE, name, cas.status);

    if (cas.status == UT_PASS)
        suite->cnpassed++;
    else
        suite->cnfailed++;
}

static void run_suite(struct utsuite *suite)
{
    if ((utest_ctx.flags & UTF_STOPONSUITE) && atomic_load(&utest_ctx.stop)) {
        lock();
        utest_ctx.snskipped++;
        unlock();
        return;
    }

    if (utest_ctx.flags & UTF_SHOWSUITE)
        utbuf_printb(&suite->buf, UT_SUITE, suite->name);

    suite->func(suite);

    if ((utest_ctx.flags & UTF_SHOWSUITE) || suite->cnfailed)
        utbuf_printe(&suite->buf, UT_SUITE, suite->name,
                     suite->cnfailed ? UT_FAIL : UT_PASS);

    lock();

    /* flush under the lock so suite outputs never interleave */
    utbuf_flush(&suite->buf, stdout);

    if (suite->cnfailed) {
        utest_ctx.snfailed++;
        if (utest_ctx.flags & UTF_STOPONSUITE)
            atomic_store(&utest_ctx.stop, true);
    } else {
        utest_ctx.snpassed++;
    }

    utest_ctx.cnpassed += suite->cnpassed;
    utest_ctx.cnfailed += suite->cnfailed;
    utest_ctx.cnskipped += suite->cnskipped;

    unlock();
}

static void *run_suite_thread(void *arg)
{
    size_t idx;

    (void)arg;
    while ((idx = atomic_fetch_add(&utest_ctx.nextsidx, 1)) < utest_ctx.nsuites)
        run_suite(&utest_ctx.suites[idx]);

    return NULL;
}

int ut_runsuite(const char *name)
{
    if (name == NULL)
        return -1;

    for (size_t i = 0; i < utest_ctx.nsuites; i++) {
        if (strcmp(utest_ctx.suites[i].name, name) == 0) {
            run_suite(&utest_ctx.suites[i]);
            return 0;
        }
    }

    return -1;
}

void ut_runsuites(void)
{
    for (size_t i = 0; i < utest_ctx.nsuites; i++)
        run_suite(&utest_ctx.suites[i]);
}

void ut_runsuites_th(int nthreads)
{
    pthread_t *pool;

    if (nthreads <= 0)
        die("invalid number of threads");

    /* more threads than suites would only sit idle */
    if ((size_t)nthreads > utest_ctx.nsuites)
        nthreads = (int)utest_ctx.nsuites;
    if (nthreads == 0)
        return;

    atomic_store(&utest_ctx.stop, false);
    atomic_store(&utest_ctx.nextsidx, 0);

    pool = calloc((size_t)nthreads, sizeof(pthread_t));
    if (pool == NULL)
        die(strerror(ENOMEM));

    for (int i = 0; i < nthreads; i++)
        check(pthread_create(&pool[i], NULL, run_suite_thread, NULL));
    for (int i = 0; i < nthreads; i++)
        check(pthread_join(pool[i], NULL));

    free(pool);
}

void ut_showsuites(void)
{
    size_t maxlen = 0;
    size_t colwidth, ncols;

    for (size_t i = 0; i < utest_ctx.nsuites; i++)
        maxlen = MAX(maxlen, strlen(utest_ctx.suites[i].name));

    colwidth = maxlen + 2; /* padding between columns */
    ncols = MAX(TTY_WIDTH / colwidth, 1);

    fprintf(stdout, "available test suites (%zu):\n", utest_ctx.nsuites);
    for (size_t i = 0; i < utest_ctx.nsuites; i++) {
        if (i > 0 && i % ncols == 0)
            fputc('\n', stdout);
        fprintf(stdout, "  %-*s", (int)colwidth, utest_ctx.suites[i].name);
    }
    fputc('\n', stdout);
}

static void grow_buf(struct utbuf *buf, size_t needed)
{
    size_t newcap = MAX(buf->bufcap * GROW_FACTOR, needed);
    char *p = realloc(buf->buf, newcap);

    if (p == NULL)
        die(strerror(ENOMEM));
    buf->buf = p;
    buf->bufcap = newcap;
}

static void vprintf_buf(struct utbuf *buf, const char *fmt, va_list ap)
{
    va_list ap2;
    int nw;

    va_copy(ap2, ap);
    nw = vsnprintf(NULL, 0, fmt, ap2); /* dry run */
    va_end(ap2);

    if (nw < 0)
        die("invalid format");

    /* one extra byte for the terminating '\0' written by vsnprintf */
    if ((size_t)nw + 1 > buf->bufcap - buf->bufsz)
        grow_buf(buf, buf->bufsz + (size_t)nw + 1);

    vsnprintf(buf->buf + buf->bufsz, buf->bufcap - buf->bufsz, fmt, ap);
    buf->bufsz += (size_t)nw;
}

static void printf_buf(struct utbuf *buf, const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    vprintf_buf(buf, fmt, ap);
    va_end(ap);
}

void utbuf_init(struct utbuf *buf, size_t cap)
{
    cap = MAX(cap, 1);
    buf->buf = malloc(cap);
    if (buf->buf == NULL)
        die(strerror(ENOMEM));
    buf->buf[0] = '\0';
    buf->bufsz = 0;
    buf->bufcap = cap;
}

void utbuf_fini(struct utbuf *buf)
{
    free(buf->buf);
    memset(buf, 0, sizeof(*buf));
}

void utbuf_flush(struct utbuf *buf, FILE *stream)
{
    fwrite(buf->buf, 1, buf->bufsz, stream);
    fflush(stream);
    buf->bufsz = 0;
}

void utbuf_printb(struct utbuf *buf, int type, const char *name)
{
    printf_buf(buf, "%s[%sRUNNING%s] TEST %s: %s\n",
               type == UT_CASE ? " |- " : "", color(COLCYAN), color(COLRESET),
               type == UT_CASE ? "CASE" : "SUITE", name);
}

void utbuf_printe(struct utbuf *buf, int type, const char *name, int stat)
{
    printf_buf(buf, "%s[%s%s%s ] TEST %s: %s\n", type == UT_CASE ? " |- " : "",
               color(stat == UT_PASS ? COLGREEN : COLRED),
               stat == UT_PASS ? "PASSED" : "FAILED", color(COLRESET),
               type == UT_CASE ? "CASE" : "SUITE", name);
}

void utbuf_printstats(struct utbuf *buf, struct ut_stats *stats)
{
    size_t cntotal = stats->cnpassed + stats->cnfailed + stats->cnskipped;
    size_t sntotal = stats->snpassed + stats->snfailed + stats->snskipped;
    double elapsed = elapsed_ms(&stats->start, &stats->end);

    printf_buf(buf, "\n");
    printf_buf(buf,
               "[CASES ] skipped: %zu/%zu, failed: %zu/%zu, passed: %zu/%zu\n",
               stats->cnskipped, cntotal, stats->cnfailed, cntotal,
               stats->cnpassed, cntotal);
    printf_buf(buf,
               "[SUITES] skipped: %zu/%zu, failed: %zu/%zu, passed: %zu/%zu\n",
               stats->snskipped, sntotal, stats->snfailed, sntotal,
               stats->snpassed, sntotal);

    if (elapsed > 1000.0)
        printf_buf(buf, "time:  %.2f s\n", elapsed / 1000.0);
    else
        printf_buf(buf, "time:  %.2f ms\n", elapsed);
}

void utbuf_printassert(struct utbuf *buf, int line, const char *file,
                       const char *fmt, ...)
{
    va_list ap;

    printf_buf(buf, "   |- %s:%d assertion failed\n", file, line);
    printf_buf(buf, "   |  ");
    va_start(ap, fmt);
    vprintf_buf(buf, fmt, ap);
    va_end(ap);
    printf_buf(buf, "\n");
}

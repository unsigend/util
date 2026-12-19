/* utest checks itself through its public buffer API and by running cases
 * against a private suite, so the global test context is never touched. */

#include <stdlib.h>
#include <string.h>

#include <utest.h>

/* Run a case function against a private case object and keep the output. */
static int run_private(utcase_func func, struct utbuf *buf)
{
    struct utcase c = {.name = "private", .status = UT_PASS, .buf = buf};

    func(&c);
    return c.status;
}

UTEST_CASE(fail_null_str)
{
    const char *s = NULL;

    EXPECT_EQ_STR(s, "x");
}

UTEST_CASE(fail_null_expect) { EXPECT_EQ_STR("x", NULL); }

UTEST_CASE(fail_int) { EXPECT_EQ_INT(-1, 2); }

UTEST_CASE(pass_all)
{
    int x = 0;

    EXPECT_TRUE(1);
    EXPECT_FALSE(0);
    EXPECT_NULL(NULL);
    EXPECT_NOTNULL(&x);
    EXPECT_EQ_PTR(&x, &x);
    EXPECT_LT_PTR(&x, &x + 1);
    EXPECT_EQ_INT(-5, -5);
    EXPECT_GT_UINT(3u, 2u);
    EXPECT_EQ_CHAR('a', 'a');
    EXPECT_LT_UCHAR(1, 200);
    EXPECT_GE_DOUBLE(1.5, 1.5);
    EXPECT_LT_STR("abc", "abd");
    EXPECT_NE_STR("a", "b");
}

UTEST_CASE(buffer_exact_fit)
{
    struct utbuf buf;
    const char *expect = "   |- f:1 assertion failed\n   |  x\n";

    /* the first line is exactly 27 bytes: no room for the '\0' */
    utbuf_init(&buf, 27);
    utbuf_printassert(&buf, 1, "f", "%s", "x");

    EXPECT_EQ_UINT(buf.bufsz, strlen(expect));
    EXPECT_EQ_UINT(strlen(buf.buf), buf.bufsz);
    EXPECT_EQ_STR(buf.buf, expect);

    utbuf_fini(&buf);
    EXPECT_NULL(buf.buf);
}

UTEST_CASE(buffer_grow)
{
    struct utbuf buf;
    char big[5000];

    memset(big, 'a', sizeof(big) - 1);
    big[sizeof(big) - 1] = '\0';

    utbuf_init(&buf, 0);
    for (int i = 0; i < 4; i++)
        utbuf_printassert(&buf, i, "file.c", "%s", big);

    EXPECT_GE_UINT(buf.bufcap, buf.bufsz + 1);
    EXPECT_EQ_UINT(strlen(buf.buf), buf.bufsz);
    EXPECT_NOTNULL(strstr(buf.buf, "file.c:3 assertion failed"));

    utbuf_fini(&buf);
}

UTEST_CASE(buffer_status)
{
    struct utbuf buf;

    utbuf_init(&buf, 16);
    utbuf_printb(&buf, UT_SUITE, "s");
    utbuf_printe(&buf, UT_CASE, "c", UT_FAIL);
    utbuf_printe(&buf, UT_SUITE, "s", UT_PASS);

    EXPECT_NOTNULL(strstr(buf.buf, "RUNNING"));
    EXPECT_NOTNULL(strstr(buf.buf, "TEST SUITE: s\n"));
    EXPECT_NOTNULL(strstr(buf.buf, " |- "));
    EXPECT_NOTNULL(strstr(buf.buf, "FAILED"));
    EXPECT_NOTNULL(strstr(buf.buf, "TEST CASE: c\n"));
    EXPECT_NOTNULL(strstr(buf.buf, "PASSED"));

    utbuf_fini(&buf);
}

UTEST_CASE(assert_fail)
{
    struct utbuf buf;

    utbuf_init(&buf, 64);

    EXPECT_EQ_INT(run_private(UT_CASE_NAME(fail_null_str), &buf), UT_FAIL);
    EXPECT_NOTNULL(strstr(buf.buf, "actual was NULL"));
    /* no stray '\0' bytes in the message */
    EXPECT_EQ_UINT(strlen(buf.buf), buf.bufsz);

    EXPECT_EQ_INT(run_private(UT_CASE_NAME(fail_null_expect), &buf), UT_FAIL);
    EXPECT_NOTNULL(strstr(buf.buf, "actual was \"x\""));

    EXPECT_EQ_INT(run_private(UT_CASE_NAME(fail_int), &buf), UT_FAIL);
    EXPECT_NOTNULL(strstr(buf.buf, "expect -1 == 2, actual was -1"));

    EXPECT_EQ_INT(run_private(UT_CASE_NAME(pass_all), &buf), UT_PASS);

    utbuf_fini(&buf);
}

UTEST_CASE(assert_once)
{
    int i = 0;
    const char *strs[] = {"a", "b"};
    const char **p = strs;

    /* every argument is evaluated exactly once */
    EXPECT_EQ_INT(i++, 0);
    EXPECT_EQ_INT(i, 1);
    EXPECT_EQ_STR(*p++, "a");
    EXPECT_EQ_PTR(p, &strs[1]);

    /* expands to a single statement */
    if (i)
        EXPECT_TRUE(i);
    else
        EXPECT_FALSE(i);
}

UTEST_CASE(runcase_count)
{
    struct utsuite s;

    memset(&s, 0, sizeof(s));
    utbuf_init(&s.buf, 64);

    ut_runcase(&s, "fail", UT_CASE_NAME(fail_int));
    ut_runcase(&s, "pass", UT_CASE_NAME(pass_all));

    EXPECT_EQ_UINT(s.cntotal, 2);
    EXPECT_EQ_UINT(s.cnfailed, 1);
    EXPECT_EQ_UINT(s.cnpassed, 1);
    EXPECT_NOTNULL(strstr(s.buf.buf, "FAILED"));

    utbuf_fini(&s.buf);
}

UTEST_SUITE(utest)
{
    UTEST_RUNCASE(buffer_exact_fit);
    UTEST_RUNCASE(buffer_grow);
    UTEST_RUNCASE(buffer_status);
    UTEST_RUNCASE(assert_fail);
    UTEST_RUNCASE(assert_once);
    UTEST_RUNCASE(runcase_count);
}

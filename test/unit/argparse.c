

#include <argparse.h>
#include <utest.h>

#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int bool_cb_count = 0;
static bool bool_cb_seen_dest = false;

static void bool_cb(struct argparse *ctx, struct argparse_opt *opt)
{
    (void)ctx;
    bool_cb_count++;
    if (opt && opt->dest)
        bool_cb_seen_dest = *(bool *)opt->dest;
}

UTEST_CASE(bool)
{
    {
        struct argparse ctx;
        bool aflag = false;
        bool bflag = false;
        bool cflag = false;
        bool vflag = false;
        struct argparse_opt opts[] = {
            OPT_BOOL('a', "all", "", &aflag),
            OPT_BOOL('b', "binary", "", &bflag),
            OPT_BOOL('c', "check", "", &cflag),
            OPT_DECL(_OPT_BOOL, 'v', "verbose", "", &vflag, OPT_NONE, bool_cb),
            OPT_END(),
        };
        char *argv[] = {"-a", "--binary", "-cv"};

        bool_cb_count = 0;
        bool_cb_seen_dest = false;
        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), 0);
        EXPECT_TRUE(aflag);
        EXPECT_TRUE(bflag);
        EXPECT_TRUE(cflag);
        EXPECT_TRUE(vflag);
        EXPECT_EQ_INT(bool_cb_count, 1);
        EXPECT_TRUE(bool_cb_seen_dest);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        bool aflag = false;
        bool bflag = false;
        bool cflag = false;
        struct argparse_opt opts[] = {
            OPT_BOOL('a', "all", "", &aflag),
            OPT_BOOL('b', "binary", "", &bflag),
            OPT_BOOL('c', "check", "", &cflag),
            OPT_END(),
        };
        char *argv[] = {"-abc"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_TRUE(aflag);
        EXPECT_TRUE(bflag);
        EXPECT_TRUE(cflag);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        bool aflag = false;
        struct argparse_opt opts[] = {
            OPT_BOOL('a', "all", "", &aflag),
            OPT_END(),
        };
        char *argv[] = {"--all", "input.o", "--", "--unknown", "-a"};
        char **remv;

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 5, argv), 0);
        EXPECT_TRUE(aflag);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 3);
        remv = argparse_getremargv(&ctx);
        EXPECT_NOTNULL(remv);
        EXPECT_EQ_STR(remv[0], "input.o");
        EXPECT_EQ_STR(remv[1], "--unknown");
        EXPECT_EQ_STR(remv[2], "-a");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        bool aflag = false;
        struct argparse_opt opts[] = {
            OPT_BOOL('a', "all", "", &aflag),
            OPT_END(),
        };
        char *argv[] = {"-x", "-a"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), -1);
        EXPECT_FALSE(aflag);
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        bool aflag = false;
        struct argparse_opt opts[] = {
            OPT_BOOL('a', "all", "", &aflag),
            OPT_END(),
        };
        char *argv[] = {"--unknown", "-a"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        argparse_setflags(&ctx, ARG_IGNORE);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_TRUE(aflag);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        bool aflag = false;
        struct argparse_opt opts[] = {
            OPT_BOOL('a', "all", "", &aflag),
            OPT_END(),
        };
        char **argv0 = NULL;

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 0, NULL), 0);
        EXPECT_FALSE(aflag);
        argparse_fini(&ctx);

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 0, argv0), 0);
        EXPECT_FALSE(aflag);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        EXPECT_EQ_PTR(argparse_getremargv(&ctx), NULL);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        bool aflag = false;
        bool bflag = false;
        bool cflag = false;
        struct argparse_opt opts[] = {
            OPT_BOOL('a', "all", "", &aflag),
            OPT_BOOL('b', "binary", "", &bflag),
            OPT_BOOL('c', "check", "", &cflag),
            OPT_END(),
        };
        char *argv[] = {"--all", "--all", "-bb", "-c", "-a"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 5, argv), 0);
        EXPECT_TRUE(aflag);
        EXPECT_TRUE(bflag);
        EXPECT_TRUE(cflag);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        bool aflag = false;
        struct argparse_opt opts[] = {
            OPT_BOOL('a', "all", "", &aflag),
            OPT_END(),
        };
        char *argv[] = {"--", "-a", "--all", "file.o"};
        char **remv;

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 4, argv), 0);
        EXPECT_FALSE(aflag);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 3);
        remv = argparse_getremargv(&ctx);
        EXPECT_NOTNULL(remv);
        EXPECT_EQ_STR(remv[0], "-a");
        EXPECT_EQ_STR(remv[1], "--all");
        EXPECT_EQ_STR(remv[2], "file.o");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        bool aflag = false;
        bool bflag = false;
        struct argparse_opt opts[] = {
            OPT_BOOL('a', "all", "", &aflag),
            OPT_BOOL('b', "binary", "", &bflag),
            OPT_END(),
        };
        char *argv[] = {"-x", "--unknown", "-ab"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        argparse_setflags(&ctx, ARG_IGNORE);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), 0);
        EXPECT_TRUE(aflag);
        EXPECT_TRUE(bflag);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        bool aflag = false;
        struct argparse_opt opts[] = {
            OPT_BOOL('a', "all", "", &aflag),
            OPT_END(),
        };
        char *argv[] = {"--unknown", "input.o", "--", "-a"};
        char **remv;

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        argparse_setflags(&ctx, ARG_IGNORE);
        EXPECT_EQ_INT(argparse_parse(&ctx, 4, argv), 0);
        EXPECT_FALSE(aflag);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 2);
        remv = argparse_getremargv(&ctx);
        EXPECT_NOTNULL(remv);
        EXPECT_EQ_STR(remv[0], "input.o");
        EXPECT_EQ_STR(remv[1], "-a");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }
}

static int int_cb_count = 0;
static int int_cb_seen_dest = 0;

static void int_cb(struct argparse *ctx, struct argparse_opt *opt)
{
    (void)ctx;
    int_cb_count++;
    if (opt && opt->dest)
        int_cb_seen_dest = *(int *)opt->dest;
}

static char int_order_seq[8];
static int int_order_seq_n;

static void int_order_cb(struct argparse *ctx, struct argparse_opt *opt)
{
    (void)ctx;
    if (opt && int_order_seq_n < 8)
        int_order_seq[int_order_seq_n++] = opt->sname;
}

UTEST_CASE(int)
{
    {
        struct argparse ctx;
        int level = 0;
        struct argparse_opt opts[] = {
            OPT_INT('O', "opt-level", "", &level, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-O", "2"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_EQ_INT(level, 2);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int jobs = 0;
        struct argparse_opt opts[] = {
            OPT_INT('j', "jobs", "", &jobs, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--jobs", "16"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_EQ_INT(jobs, 16);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int number = 0;
        struct argparse_opt opts[] = {
            OPT_INT('n', "number", "", &number, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-n6"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_EQ_INT(number, 6);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int number = 0;
        struct argparse_opt opts[] = {
            OPT_INT('n', "number", "", &number, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-n", "6"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_EQ_INT(number, 6);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int number = 0;
        struct argparse_opt opts[] = {
            OPT_INT('n', "number", "", &number, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--number", "6"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_EQ_INT(number, 6);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int number = 0;
        struct argparse_opt opts[] = {
            OPT_INT('n', "number", "", &number, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--number=6"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_EQ_INT(number, 6);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int level = -1;
        int jobs = -1;
        int warn = -1;
        struct argparse_opt opts[] = {
            OPT_INT('O', "opt-level", "", &level, OPT_REQUIRED),
            OPT_INT('j', "jobs", "", &jobs, OPT_REQUIRED),
            OPT_INT('W', "warn", "", &warn, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"-O", "3", "--jobs",  "4",
                        "-W", "2", "file1.c", "file2.c"};
        char **remv;

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 8, argv), 0);
        EXPECT_EQ_INT(level, 3);
        EXPECT_EQ_INT(jobs, 4);
        EXPECT_EQ_INT(warn, 2);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 2);
        remv = argparse_getremargv(&ctx);
        EXPECT_NOTNULL(remv);
        EXPECT_EQ_STR(remv[0], "file1.c");
        EXPECT_EQ_STR(remv[1], "file2.c");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int number = 7;
        struct argparse_opt opts[] = {
            OPT_INT('n', "number", "", &number, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"-n6"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_EQ_INT(number, 6);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int number = 7;
        struct argparse_opt opts[] = {
            OPT_INT('n', "number", "", &number, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"--number", "6"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_EQ_INT(number, 6);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int number = 7;
        struct argparse_opt opts[] = {
            OPT_INT('n', "number", "", &number, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"--number=6"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_EQ_INT(number, 6);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int signedv = 0;
        int zerov = -1;
        int hexx = 0;
        struct argparse_opt opts[] = {
            OPT_INT('s', "signed", "", &signedv, OPT_REQUIRED),
            OPT_INT('z', "zero", "", &zerov, OPT_REQUIRED),
            OPT_INT('x', "hex", "", &hexx, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--signed", "-12", "--zero", "0", "--hex", "0x10"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 6, argv), 0);
        EXPECT_EQ_INT(signedv, -12);
        EXPECT_EQ_INT(zerov, 0);
        EXPECT_EQ_INT(hexx, 16);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int hexx = 0;
        int octv = 0;
        int negv = 0;
        int plusv = 0;
        struct argparse_opt opts[] = {
            OPT_INT('x', "hex", "", &hexx, OPT_REQUIRED),
            OPT_INT('o', "oct", "", &octv, OPT_REQUIRED),
            OPT_INT('n', "neg", "", &negv, OPT_REQUIRED),
            OPT_INT('p', "plus", "", &plusv, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-x0x20", "-o", "077", "--neg=-9", "--plus", "+12"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 6, argv), 0);
        EXPECT_EQ_INT(hexx, 32);
        EXPECT_EQ_INT(octv, 63);
        EXPECT_EQ_INT(negv, -9);
        EXPECT_EQ_INT(plusv, 12);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int value = 7;
        struct argparse_opt opts[] = {
            OPT_INT('n', "number", "", &value, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"-n", "33"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_EQ_INT(value, 33);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int value = 7;
        struct argparse_opt opts[] = {
            OPT_INT('n', "number", "", &value, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"-n", "input.c"};
        char **remv;

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_EQ_INT(value, 7);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 1);
        remv = argparse_getremargv(&ctx);
        EXPECT_NOTNULL(remv);
        EXPECT_EQ_STR(remv[0], "input.c");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int level = 0;
        struct argparse_opt opts[] = {
            OPT_INT('O', "opt-level", "", &level, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-O", "12abc"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), -1);
        EXPECT_EQ_INT(level, 0);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int level = 0;
        struct argparse_opt opts[] = {
            OPT_INT('O', "opt-level", "", &level, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--opt-level"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), -1);
        EXPECT_EQ_INT(level, 0);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int level = 0;
        struct argparse_opt opts[] = {
            OPT_INT('O', "opt-level", "", &level, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-O", "2147483648"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), -1);
        EXPECT_EQ_INT(level, 0);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int level = 0;
        struct argparse_opt opts[] = {
            OPT_INT('O', "opt-level", "", &level, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-X", "-O", "2"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), -1);
        EXPECT_EQ_INT(level, 0);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int level = 0;
        struct argparse_opt opts[] = {
            OPT_INT('O', "opt-level", "", &level, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--unknown", "-O", "2"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        argparse_setflags(&ctx, ARG_IGNORE);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), 0);
        EXPECT_EQ_INT(level, 2);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int jobs = 3;
        struct argparse_opt opts[] = {
            OPT_INT('j', "jobs", "", &jobs, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--", "-j", "9", "file.o"};
        char **remv;

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 4, argv), 0);
        EXPECT_EQ_INT(jobs, 3);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 3);
        remv = argparse_getremargv(&ctx);
        EXPECT_NOTNULL(remv);
        EXPECT_EQ_STR(remv[0], "-j");
        EXPECT_EQ_STR(remv[1], "9");
        EXPECT_EQ_STR(remv[2], "file.o");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int threshold = 0;
        struct argparse_opt opts[] = {
            OPT_DECL(_OPT_INT, 't', "threshold", "", &threshold, OPT_REQUIRED,
                     int_cb),
            OPT_END(),
        };
        char *argv[] = {"--threshold", "42"};

        int_cb_count = 0;
        int_cb_seen_dest = 0;
        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_EQ_INT(threshold, 42);
        EXPECT_EQ_INT(int_cb_count, 1);
        EXPECT_EQ_INT(int_cb_seen_dest, 42);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int value = 5;
        struct argparse_opt opts[] = {
            OPT_INT('n', "number", "", &value, OPT_REQUIRED),
            OPT_END(),
        };

        EXPECT_EQ_INT(argparse_parse(NULL, 1, NULL), -1);

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 0, NULL), 0);
        EXPECT_EQ_INT(value, 5);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        EXPECT_EQ_PTR(argparse_getremargv(&ctx), NULL);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int minv = 0;
        int maxv = 0;
        struct argparse_opt opts[] = {
            OPT_INT('m', "min", "", &minv, OPT_REQUIRED),
            OPT_INT('M', "max", "", &maxv, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--min", "-2147483648", "--max", "2147483647"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 4, argv), 0);
        EXPECT_EQ_INT(minv, INT_MIN);
        EXPECT_EQ_INT(maxv, INT_MAX);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int value = 11;
        struct argparse_opt opts[] = {
            OPT_INT('n', "number", "", &value, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"-n"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_EQ_INT(value, 11);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        EXPECT_EQ_PTR(argparse_getremargv(&ctx), NULL);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int n = 0;
        struct argparse_opt opts[] = {
            OPT_INT('n', "num", "", &n, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-n", "1", "-n", "2"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 4, argv), 0);
        EXPECT_EQ_INT(n, 2);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int level = 42;
        struct argparse_opt opts[] = {
            OPT_INT('O', "opt-level", "", &level, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"main.c"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_EQ_INT(level, 42);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 1);
        EXPECT_EQ_STR(argparse_getremargv(&ctx)[0], "main.c");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int a = 0;
        int b = 0;
        struct argparse_opt opts[] = {
            OPT_DECL(_OPT_INT, 'a', "aa", "", &a, OPT_REQUIRED, int_order_cb),
            OPT_DECL(_OPT_INT, 'b', "bb", "", &b, OPT_REQUIRED, int_order_cb),
            OPT_END(),
        };
        char *argv[] = {"-a", "1", "--bb", "2"};

        int_order_seq_n = 0;
        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 4, argv), 0);
        EXPECT_EQ_INT(int_order_seq_n, 2);
        EXPECT_EQ_CHAR(int_order_seq[0], 'a');
        EXPECT_EQ_CHAR(int_order_seq[1], 'b');
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int a = 0;
        int b = 0;
        struct argparse_opt opts[] = {
            OPT_DECL(_OPT_INT, 'a', "aa", "", &a, OPT_REQUIRED, int_order_cb),
            OPT_DECL(_OPT_INT, 'b', "bb", "", &b, OPT_REQUIRED, int_order_cb),
            OPT_END(),
        };
        char *argv[] = {"--bb", "2", "-a", "1"};

        int_order_seq_n = 0;
        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 4, argv), 0);
        EXPECT_EQ_INT(int_order_seq_n, 2);
        EXPECT_EQ_CHAR(int_order_seq[0], 'b');
        EXPECT_EQ_CHAR(int_order_seq[1], 'a');
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }
}

static int long_cb_count = 0;
static long long_cb_seen_dest = 0;

static void long_cb(struct argparse *ctx, struct argparse_opt *opt)
{
    (void)ctx;
    long_cb_count++;
    if (opt && opt->dest)
        long_cb_seen_dest = *(long *)opt->dest;
}

UTEST_CASE(long)
{
    {
        struct argparse ctx;
        long v = 0;
        struct argparse_opt opts[] = {
            OPT_LONG('l', "level", "", &v, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-l", "42"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_TRUE(v == 42L);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        long v = 0;
        struct argparse_opt opts[] = {
            OPT_LONG('l', "level", "", &v, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-l99"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_TRUE(v == 99L);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        long v = 0;
        struct argparse_opt opts[] = {
            OPT_LONG('l', "level", "", &v, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--level", "100"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_TRUE(v == 100L);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        long v = 0;
        struct argparse_opt opts[] = {
            OPT_LONG('l', "level", "", &v, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--level=200"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_TRUE(v == 200L);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        long a = 0;
        long b = 0;
        long c = 0;
        struct argparse_opt opts[] = {
            OPT_LONG('a', "alpha", "", &a, OPT_REQUIRED),
            OPT_LONG('b', "beta", "", &b, OPT_REQUIRED),
            OPT_LONG('c', "gamma", "", &c, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"-a", "1", "--beta=2", "-c3", "rest.o"};
        char **remv;

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 5, argv), 0);
        EXPECT_TRUE(a == 1L && b == 2L && c == 3L);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 1);
        remv = argparse_getremargv(&ctx);
        EXPECT_NOTNULL(remv);
        EXPECT_EQ_STR(remv[0], "rest.o");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        long hexv = 0;
        long octv = 0;
        long negv = 0;
        long plusv = 0;
        struct argparse_opt opts[] = {
            OPT_LONG('x', "hex", "", &hexv, OPT_REQUIRED),
            OPT_LONG('o', "oct", "", &octv, OPT_REQUIRED),
            OPT_LONG('n', "neg", "", &negv, OPT_REQUIRED),
            OPT_LONG('p', "plus", "", &plusv, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-x0x40", "-o", "0100", "--neg=-7", "--plus", "+15"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 6, argv), 0);
        EXPECT_TRUE(hexv == 64L && octv == 64L && negv == -7L && plusv == 15L);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        long v = 7;
        struct argparse_opt opts[] = {
            OPT_LONG('n', "number", "", &v, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"-n8"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_TRUE(v == 8L);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        long v = 7;
        struct argparse_opt opts[] = {
            OPT_LONG('n', "number", "", &v, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"-n", "9"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_TRUE(v == 9L);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        long v = 7;
        struct argparse_opt opts[] = {
            OPT_LONG('n', "number", "", &v, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"--number", "10"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_TRUE(v == 10L);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        long v = 7;
        struct argparse_opt opts[] = {
            OPT_LONG('n', "number", "", &v, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"--number=11"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_TRUE(v == 11L);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        long v = 7;
        struct argparse_opt opts[] = {
            OPT_LONG('n', "number", "", &v, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"-n", "notanumber"};
        char **remv;

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_TRUE(v == 7L);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 1);
        remv = argparse_getremargv(&ctx);
        EXPECT_NOTNULL(remv);
        EXPECT_EQ_STR(remv[0], "notanumber");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        long v = 13;
        struct argparse_opt opts[] = {
            OPT_LONG('z', "zzz", "", &v, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"-z"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_TRUE(v == 13L);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        EXPECT_EQ_PTR(argparse_getremargv(&ctx), NULL);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        long v = 0;
        struct argparse_opt opts[] = {
            OPT_LONG('l', "level", "", &v, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-l", "12xyz"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), -1);
        EXPECT_TRUE(v == 0L);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        long v = 0;
        struct argparse_opt opts[] = {
            OPT_LONG('l', "level", "", &v, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--level"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), -1);
        EXPECT_TRUE(v == 0L);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        long v = 0;
        struct argparse_opt opts[] = {
            OPT_LONG('l', "level", "", &v, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--level="};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), -1);
        EXPECT_TRUE(v == 0L);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        long lo = 0;
        long hi = 0;
        struct argparse_opt opts[] = {
            OPT_LONG('m', "min", "", &lo, OPT_REQUIRED),
            OPT_LONG('M', "max", "", &hi, OPT_REQUIRED),
            OPT_END(),
        };
        char minbuf[64];
        char maxbuf[64];
        snprintf(minbuf, sizeof(minbuf), "%ld", LONG_MIN);
        snprintf(maxbuf, sizeof(maxbuf), "%ld", LONG_MAX);
        char *argv[] = {"--min", minbuf, "--max", maxbuf};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 4, argv), 0);
        EXPECT_TRUE(lo == LONG_MIN && hi == LONG_MAX);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        long v = 0;
        struct argparse_opt opts[] = {
            OPT_LONG('l', "level", "", &v, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-l", "999999999999999999999999999999999999999999999"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), -1);
        EXPECT_TRUE(v == 0L);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        long v = 0;
        struct argparse_opt opts[] = {
            OPT_LONG('l', "level", "", &v, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {
            "--level=-99999999999999999999999999999999999999999999"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), -1);
        EXPECT_TRUE(v == 0L);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        long v = 0;
        struct argparse_opt opts[] = {
            OPT_LONG('l', "level", "", &v, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-X", "-l", "1"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), -1);
        EXPECT_TRUE(v == 0L);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        long v = 0;
        struct argparse_opt opts[] = {
            OPT_LONG('l', "level", "", &v, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--lev", "9"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), -1);
        EXPECT_TRUE(v == 0L);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        long v = 0;
        struct argparse_opt opts[] = {
            OPT_LONG('l', "level", "", &v, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--nosuch", "-l", "2"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        argparse_setflags(&ctx, ARG_IGNORE);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), 0);
        EXPECT_TRUE(v == 2L);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        long v = 5;
        struct argparse_opt opts[] = {
            OPT_LONG('l', "level", "", &v, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--", "-l", "9", "file.o"};
        char **remv;

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 4, argv), 0);
        EXPECT_TRUE(v == 5L);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 3);
        remv = argparse_getremargv(&ctx);
        EXPECT_NOTNULL(remv);
        EXPECT_EQ_STR(remv[0], "-l");
        EXPECT_EQ_STR(remv[1], "9");
        EXPECT_EQ_STR(remv[2], "file.o");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        long threshold = 0;
        struct argparse_opt opts[] = {
            OPT_DECL(_OPT_LONG, 't', "threshold", "", &threshold, OPT_REQUIRED,
                     long_cb),
            OPT_END(),
        };
        char *argv[] = {"--threshold=-12345"};

        long_cb_count = 0;
        long_cb_seen_dest = 0;
        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_TRUE(threshold == -12345L);
        EXPECT_EQ_INT(long_cb_count, 1);
        EXPECT_TRUE(long_cb_seen_dest == -12345L);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        long a = 0;
        long b = 0;
        struct argparse_opt opts[] = {
            OPT_DECL(_OPT_LONG, 'a', "aaa", "", &a, OPT_REQUIRED, long_cb),
            OPT_DECL(_OPT_LONG, 'b', "bbb", "", &b, OPT_REQUIRED, long_cb),
            OPT_END(),
        };
        char *argv[] = {"-a1", "--bbb=2"};

        long_cb_count = 0;
        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_TRUE(a == 1L && b == 2L);
        EXPECT_EQ_INT(long_cb_count, 2);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        long v = 3;
        struct argparse_opt opts[] = {
            OPT_LONG('l', "level", "", &v, OPT_REQUIRED),
            OPT_END(),
        };

        EXPECT_EQ_INT(argparse_parse(NULL, 1, NULL), -1);

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 0, NULL), 0);
        EXPECT_TRUE(v == 3L);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        EXPECT_EQ_PTR(argparse_getremargv(&ctx), NULL);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

#if LONG_MAX > INT_MAX
    {
        struct argparse ctx;
        long big = 0;
        struct argparse_opt opts[] = {
            OPT_LONG('b', "big", "", &big, OPT_REQUIRED),
            OPT_END(),
        };
        char bigbuf[64];
        snprintf(bigbuf, sizeof(bigbuf), "%ld", (long)INT_MAX + 1L);
        char *argv[] = {"--big", bigbuf};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_TRUE(big == (long)INT_MAX + 1L);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }
#endif

    {
        struct argparse ctx;
        long z = -1;
        struct argparse_opt opts[] = {
            OPT_LONG('z', "zero", "", &z, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-z0"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_TRUE(z == 0L);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }
}

static int str_cb_count = 0;
static char *str_cb_seen_dest = NULL;

static void str_cb(struct argparse *ctx, struct argparse_opt *opt)
{
    (void)ctx;
    str_cb_count++;
    if (opt && opt->dest)
        str_cb_seen_dest = *(char **)opt->dest;
}

UTEST_CASE(string)
{
    {
        struct argparse ctx;
        char *out = NULL;
        struct argparse_opt opts[] = {
            OPT_STR('o', "output", "", &out, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-o", "file.o"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_NOTNULL(out);
        EXPECT_EQ_STR(out, "file.o");
        EXPECT_EQ_PTR(out, argv[1]);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        char *out = NULL;
        struct argparse_opt opts[] = {
            OPT_STR('o', "output", "", &out, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-ofile.o"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_NOTNULL(out);
        EXPECT_EQ_STR(out, "file.o");
        EXPECT_EQ_PTR(out, argv[0] + 2);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        char *out = NULL;
        struct argparse_opt opts[] = {
            OPT_STR('o', "output", "", &out, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--output", "out.txt"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_NOTNULL(out);
        EXPECT_EQ_STR(out, "out.txt");
        EXPECT_EQ_PTR(out, argv[1]);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        char *out = NULL;
        struct argparse_opt opts[] = {
            OPT_STR('o', "output", "", &out, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--output=out.txt"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_NOTNULL(out);
        EXPECT_EQ_STR(out, "out.txt");
        EXPECT_EQ_PTR(out, argv[0] + 9);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        char *a = NULL;
        char *b = NULL;
        char *c = NULL;
        struct argparse_opt opts[] = {
            OPT_STR('a', "aaa", "", &a, OPT_REQUIRED),
            OPT_STR('b', "bbb", "", &b, OPT_REQUIRED),
            OPT_STR('c', "ccc", "", &c, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"-a", "one", "--bbb=two", "-cthree", "tail"};
        char **remv;

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 5, argv), 0);
        EXPECT_NOTNULL(a);
        EXPECT_NOTNULL(b);
        EXPECT_NOTNULL(c);
        EXPECT_EQ_STR(a, "one");
        EXPECT_EQ_STR(b, "two");
        EXPECT_EQ_STR(c, "three");
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 1);
        remv = argparse_getremargv(&ctx);
        EXPECT_NOTNULL(remv);
        EXPECT_EQ_STR(remv[0], "tail");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        char *path = NULL;
        struct argparse_opt opts[] = {
            OPT_STR('I', "include", "", &path, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-I", "./include/with spaces"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_NOTNULL(path);
        EXPECT_EQ_STR(path, "./include/with spaces");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        char *flagish = NULL;
        struct argparse_opt opts[] = {
            OPT_STR('x', "extra", "", &flagish, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-x", "-notanoption"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_NOTNULL(flagish);
        EXPECT_EQ_STR(flagish, "-notanoption");
        EXPECT_EQ_PTR(flagish, argv[1]);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        char *tag = NULL;
        struct argparse_opt opts[] = {
            OPT_STR('t', "tag", "", &tag, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"-t", "value"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_NOTNULL(tag);
        EXPECT_EQ_STR(tag, "value");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        char *tag = NULL;
        struct argparse_opt opts[] = {
            OPT_STR('t', "tag", "", &tag, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"-tglued"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_NOTNULL(tag);
        EXPECT_EQ_STR(tag, "glued");
        EXPECT_EQ_PTR(tag, argv[0] + 2);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        char *tag = NULL;
        struct argparse_opt opts[] = {
            OPT_STR('t', "tag", "", &tag, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"--tag", "opt"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_NOTNULL(tag);
        EXPECT_EQ_STR(tag, "opt");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        char *tag = NULL;
        struct argparse_opt opts[] = {
            OPT_STR('t', "tag", "", &tag, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"--tag=opt"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_NOTNULL(tag);
        EXPECT_EQ_STR(tag, "opt");
        EXPECT_EQ_PTR(tag, argv[0] + 6);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        char *tag = (char *)"default";
        struct argparse_opt opts[] = {
            OPT_STR('t', "tag", "", &tag, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"-t", "--looks-like-long"};
        char **remv;

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_NOTNULL(tag);
        EXPECT_EQ_STR(tag, "--looks-like-long");
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        remv = argparse_getremargv(&ctx);
        EXPECT_EQ_PTR(remv, NULL);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        char *tag = (char *)"keep";
        struct argparse_opt opts[] = {
            OPT_STR('t', "tag", "", &tag, OPT_OPTIONAL),
            OPT_END(),
        };
        char empty[] = "";
        char *argv[] = {"-t", empty};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_NOTNULL(tag);
        EXPECT_EQ_STR(tag, "keep");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        char *def = NULL;
        struct argparse_opt opts[] = {
            OPT_STR('D', "define", "", &def, OPT_REQUIRED),
            OPT_END(),
        };
        char empty[] = "";
        char *argv[] = {"-D", empty};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), -1);
        EXPECT_NULL(def);
        EXPECT_EQ_STR(argparse_strerror(&ctx),
                      "invalid value for option: '-D'");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        char *def = (char *)"prior";
        struct argparse_opt opts[] = {
            OPT_STR('D', "define", "", &def, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--define="};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), -1);
        EXPECT_EQ_STR(def, "prior");
        EXPECT_EQ_STR(argparse_strerror(&ctx),
                      "missing value for option: '--define'");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        char *name = NULL;
        struct argparse_opt opts[] = {
            OPT_STR('n', "name", "", &name, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-Z", "-n", "x"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), -1);
        EXPECT_NULL(name);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        char *out = (char *)"keep";
        struct argparse_opt opts[] = {
            OPT_STR('o', "output", "", &out, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-o"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), -1);
        EXPECT_EQ_STR(out, "keep");
        EXPECT_EQ_STR(argparse_strerror(&ctx),
                      "missing value for option: '-o'");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        char *name = NULL;
        struct argparse_opt opts[] = {
            OPT_STR('n', "name", "", &name, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--badopt", "-n", "ok"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        argparse_setflags(&ctx, ARG_IGNORE);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), 0);
        EXPECT_NOTNULL(name);
        EXPECT_EQ_STR(name, "ok");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        char *name = NULL;
        struct argparse_opt opts[] = {
            OPT_STR('n', "name", "", &name, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--", "-n", "v", "pos"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 4, argv), 0);
        EXPECT_NULL(name);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 3);
        char **remv = argparse_getremargv(&ctx);
        EXPECT_NOTNULL(remv);
        EXPECT_EQ_STR(remv[0], "-n");
        EXPECT_EQ_STR(remv[1], "v");
        EXPECT_EQ_STR(remv[2], "pos");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        char *path = NULL;
        struct argparse_opt opts[] = {
            OPT_DECL(_OPT_STR, 'p', "path", "", &path, OPT_REQUIRED, str_cb),
            OPT_END(),
        };
        char *argv[] = {"--path=/usr/local"};

        str_cb_count = 0;
        str_cb_seen_dest = NULL;
        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_NOTNULL(path);
        EXPECT_EQ_STR(path, "/usr/local");
        EXPECT_EQ_INT(str_cb_count, 1);
        EXPECT_NOTNULL(str_cb_seen_dest);
        EXPECT_EQ_STR(str_cb_seen_dest, "/usr/local");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        char *u = NULL;
        char *v = NULL;
        struct argparse_opt opts[] = {
            OPT_DECL(_OPT_STR, 'u', "u", "", &u, OPT_REQUIRED, str_cb),
            OPT_DECL(_OPT_STR, 'v', "v", "", &v, OPT_REQUIRED, str_cb),
            OPT_END(),
        };
        char *argv[] = {"-ua", "--v=b"};

        str_cb_count = 0;
        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_EQ_STR(u, "a");
        EXPECT_EQ_STR(v, "b");
        EXPECT_EQ_INT(str_cb_count, 2);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        char *s = (char *)"init";
        struct argparse_opt opts[] = {
            OPT_STR('s', "str", "", &s, OPT_REQUIRED),
            OPT_END(),
        };

        EXPECT_EQ_INT(argparse_parse(NULL, 1, NULL), -1);

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 0, NULL), 0);
        EXPECT_EQ_STR(s, "init");
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        EXPECT_EQ_PTR(argparse_getremargv(&ctx), NULL);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        char *utf = NULL;
        struct argparse_opt opts[] = {
            OPT_STR('m', "msg", "", &utf, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-m", "hello \xC3\xBC"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_NOTNULL(utf);
        EXPECT_EQ_STR(utf, "hello \xC3\xBC");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        char *eq = NULL;
        struct argparse_opt opts[] = {
            OPT_STR('e', "eq", "", &eq, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--eq=a=b=c"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_NOTNULL(eq);
        EXPECT_EQ_STR(eq, "a=b=c");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }
}

static int double_cb_count = 0;
static double double_cb_seen_dest = 0.0;

static void double_cb(struct argparse *ctx, struct argparse_opt *opt)
{
    (void)ctx;
    double_cb_count++;
    if (opt && opt->dest)
        double_cb_seen_dest = *(double *)opt->dest;
}

UTEST_CASE(double)
{
    {
        struct argparse ctx;
        double x = 0.0;
        struct argparse_opt opts[] = {
            OPT_DOUBLE('d', "depth", "", &x, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-d", "2.5"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_EQ_DOUBLE(x, 2.5);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }
    {
        struct argparse ctx;
        double x = 0.0;
        struct argparse_opt opts[] = {
            OPT_DOUBLE('d', "depth", "", &x, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-d3.25"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_EQ_DOUBLE(x, 3.25);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        double x = 0.0;
        struct argparse_opt opts[] = {
            OPT_DOUBLE('d', "depth", "", &x, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--depth", "1.0"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_EQ_DOUBLE(x, 1.0);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        double x = 0.0;
        struct argparse_opt opts[] = {
            OPT_DOUBLE('d', "depth", "", &x, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--depth=-4.5"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_EQ_DOUBLE(x, -4.5);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        double a = 0.0;
        double b = 0.0;
        double c = 0.0;
        struct argparse_opt opts[] = {
            OPT_DOUBLE('a', "alpha", "", &a, OPT_REQUIRED),
            OPT_DOUBLE('b', "beta", "", &b, OPT_REQUIRED),
            OPT_DOUBLE('c', "gamma", "", &c, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"-a", "0.5", "--beta=1.25", "-c2", "out.bin"};
        char **remv;

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 5, argv), 0);
        EXPECT_EQ_DOUBLE(a, 0.5);
        EXPECT_EQ_DOUBLE(b, 1.25);
        EXPECT_EQ_DOUBLE(c, 2.0);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 1);
        remv = argparse_getremargv(&ctx);
        EXPECT_NOTNULL(remv);
        EXPECT_EQ_STR(remv[0], "out.bin");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        double sci = 0.0;
        double expv = 0.0;
        double plus = 0.0;
        struct argparse_opt opts[] = {
            OPT_DOUBLE('s', "sci", "", &sci, OPT_REQUIRED),
            OPT_DOUBLE('e', "exp", "", &expv, OPT_REQUIRED),
            OPT_DOUBLE('p', "plus", "", &plus, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-s", "1e2", "--exp", "2.5e-1", "--plus", "+3.0"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 6, argv), 0);
        EXPECT_EQ_DOUBLE(sci, 100.0);
        EXPECT_EQ_DOUBLE(expv, 0.25);
        EXPECT_EQ_DOUBLE(plus, 3.0);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        double x = 0.0;
        struct argparse_opt opts[] = {
            OPT_DOUBLE('x', "hexflt", "", &x, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--hexflt=0x1p-1"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_EQ_DOUBLE(x, 0.5);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        double x = 7.0;
        struct argparse_opt opts[] = {
            OPT_DOUBLE('n', "number", "", &x, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"-n8.5"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_EQ_DOUBLE(x, 8.5);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        double x = 7.0;
        struct argparse_opt opts[] = {
            OPT_DOUBLE('n', "number", "", &x, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"-n", "9.0"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_EQ_DOUBLE(x, 9.0);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        double x = 7.0;
        struct argparse_opt opts[] = {
            OPT_DOUBLE('n', "number", "", &x, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"--number", "10.5"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_EQ_DOUBLE(x, 10.5);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        double x = 7.0;
        struct argparse_opt opts[] = {
            OPT_DOUBLE('n', "number", "", &x, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"--number=11.25"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_EQ_DOUBLE(x, 11.25);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        double x = 7.0;
        struct argparse_opt opts[] = {
            OPT_DOUBLE('n', "number", "", &x, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"-n", "not_a_float"};
        char **remv;

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_EQ_DOUBLE(x, 7.0);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 1);
        remv = argparse_getremargv(&ctx);
        EXPECT_NOTNULL(remv);
        EXPECT_EQ_STR(remv[0], "not_a_float");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        double x = 0.0;
        struct argparse_opt opts[] = {
            OPT_DOUBLE('d', "depth", "", &x, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-d", "3.14x"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), -1);
        EXPECT_EQ_DOUBLE(x, 0.0);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        double x = 0.0;
        struct argparse_opt opts[] = {
            OPT_DOUBLE('d', "depth", "", &x, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--depth"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), -1);
        EXPECT_EQ_DOUBLE(x, 0.0);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        double x = 0.0;
        struct argparse_opt opts[] = {
            OPT_DOUBLE('d', "depth", "", &x, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--depth="};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), -1);
        EXPECT_EQ_DOUBLE(x, 0.0);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        double x = 0.0;
        struct argparse_opt opts[] = {
            OPT_DOUBLE('d', "depth", "", &x, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-d", "1e9999"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), -1);
        EXPECT_EQ_DOUBLE(x, 0.0);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        double x = 0.0;
        struct argparse_opt opts[] = {
            OPT_DOUBLE('d', "depth", "", &x, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-X", "-d", "1.0"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), -1);
        EXPECT_EQ_DOUBLE(x, 0.0);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        double x = 0.0;
        struct argparse_opt opts[] = {
            OPT_DOUBLE('d', "depth", "", &x, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--unknown", "-d", "2.0"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        argparse_setflags(&ctx, ARG_IGNORE);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), 0);
        EXPECT_EQ_DOUBLE(x, 2.0);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }
    {
        struct argparse ctx;
        double x = 1.0;
        struct argparse_opt opts[] = {
            OPT_DOUBLE('d', "depth", "", &x, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--", "-d", "9.0", "data.txt"};
        char **remv;

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 4, argv), 0);
        EXPECT_EQ_DOUBLE(x, 1.0);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 3);
        remv = argparse_getremargv(&ctx);
        EXPECT_NOTNULL(remv);
        EXPECT_EQ_STR(remv[0], "-d");
        EXPECT_EQ_STR(remv[1], "9.0");
        EXPECT_EQ_STR(remv[2], "data.txt");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        double t = 0.0;
        struct argparse_opt opts[] = {
            OPT_DECL(_OPT_DOUBLE, 't', "tol", "", &t, OPT_REQUIRED, double_cb),
            OPT_END(),
        };
        char *argv[] = {"--tol", "0.001"};

        double_cb_count = 0;
        double_cb_seen_dest = 0.0;
        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_EQ_DOUBLE(t, 0.001);
        EXPECT_EQ_INT(double_cb_count, 1);
        EXPECT_EQ_DOUBLE(double_cb_seen_dest, 0.001);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        double a = 0.0;
        double b = 0.0;
        struct argparse_opt opts[] = {
            OPT_DECL(_OPT_DOUBLE, 'a', "aaa", "", &a, OPT_REQUIRED, double_cb),
            OPT_DECL(_OPT_DOUBLE, 'b', "bbb", "", &b, OPT_REQUIRED, double_cb),
            OPT_END(),
        };
        char *argv[] = {"-a0.5", "--bbb=1.5"};

        double_cb_count = 0;
        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_EQ_DOUBLE(a, 0.5);
        EXPECT_EQ_DOUBLE(b, 1.5);
        EXPECT_EQ_INT(double_cb_count, 2);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        double x = 3.0;
        struct argparse_opt opts[] = {
            OPT_DOUBLE('d', "depth", "", &x, OPT_REQUIRED),
            OPT_END(),
        };

        EXPECT_EQ_INT(argparse_parse(NULL, 1, NULL), -1);

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 0, NULL), 0);
        EXPECT_EQ_DOUBLE(x, 3.0);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        EXPECT_EQ_PTR(argparse_getremargv(&ctx), NULL);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        double x = 0.0;
        struct argparse_opt opts[] = {
            OPT_DOUBLE('d', "depth", "", &x, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-d", "  \t42"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_EQ_DOUBLE(x, 42.0);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        double x = 0.0;
        struct argparse_opt opts[] = {
            OPT_DOUBLE('d', "depth", "", &x, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-d", "inf"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_EQ_DOUBLE(x, HUGE_VAL);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        double x = 2.5;
        struct argparse_opt opts[] = {
            OPT_DOUBLE('d', "depth", "", &x, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"-d"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_EQ_DOUBLE(x, 2.5);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        EXPECT_EQ_PTR(argparse_getremargv(&ctx), NULL);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }
}

static int list_cb_count = 0;

static void list_cb(struct argparse *ctx, struct argparse_opt *opt)
{
    (void)ctx;
    (void)opt;
    list_cb_count++;
}

UTEST_CASE(list)
{
    {
        struct argparse ctx;
        struct argparse_list *inc = NULL;
        struct argparse_opt opts[] = {
            OPT_LIST('I', "include", "", &inc),
            OPT_END(),
        };
        char *argv[] = {"-I./include", "-I./arch", "-I./src"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), 0);
        EXPECT_NOTNULL(inc);
        EXPECT_EQ_UINT(argparse_getlistsz(inc), 3);
        EXPECT_NOTNULL(argparse_getlist(inc));
        {
            const char *exp[] = {"./include", "./arch", "./src"};
            char **items = argparse_getlist(inc);
            for (size_t i = 0; i < 3; i++)
                EXPECT_EQ_STR(items[i], exp[i]);
        }
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_list *inc = NULL;
        struct argparse_opt opts[] = {
            OPT_LIST('I', "include", "", &inc),
            OPT_END(),
        };
        char *argv[] = {"-I", "./include", "-I", "./arch"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 4, argv), 0);
        EXPECT_NOTNULL(inc);
        EXPECT_EQ_UINT(argparse_getlistsz(inc), 2);
        {
            const char *exp[] = {"./include", "./arch"};
            char **items = argparse_getlist(inc);
            for (size_t i = 0; i < 2; i++)
                EXPECT_EQ_STR(items[i], exp[i]);
        }
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_list *inc = NULL;
        struct argparse_opt opts[] = {
            OPT_LIST('I', "include", "", &inc),
            OPT_END(),
        };
        char *argv[] = {"--include=./a", "--include", "./b"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), 0);
        EXPECT_NOTNULL(inc);
        EXPECT_EQ_UINT(argparse_getlistsz(inc), 2);
        {
            const char *exp[] = {"./a", "./b"};
            char **items = argparse_getlist(inc);
            for (size_t i = 0; i < 2; i++)
                EXPECT_EQ_STR(items[i], exp[i]);
        }
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_list *inc = NULL;
        struct argparse_opt opts[] = {
            OPT_LIST('I', "include", "", &inc),
            OPT_END(),
        };
        char *argv[] = {"-I./first", "./positional", "-I./second"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), 0);
        EXPECT_NOTNULL(inc);
        EXPECT_EQ_UINT(argparse_getlistsz(inc), 2);
        {
            const char *exp[] = {"./first", "./second"};
            char **items = argparse_getlist(inc);
            for (size_t i = 0; i < 2; i++)
                EXPECT_EQ_STR(items[i], exp[i]);
        }
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 1);
        EXPECT_NOTNULL(argparse_getremargv(&ctx));
        EXPECT_EQ_STR(argparse_getremargv(&ctx)[0], "./positional");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_list *inc = NULL;
        struct argparse_opt opts[] = {
            OPT_LIST('I', "include", "", &inc),
            OPT_END(),
        };
        char *argv[] = {"-I", "./include", "./not-listed"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), 0);
        EXPECT_NOTNULL(inc);
        EXPECT_EQ_UINT(argparse_getlistsz(inc), 1);
        {
            const char *exp[] = {"./include"};
            char **items = argparse_getlist(inc);
            for (size_t i = 0; i < 1; i++)
                EXPECT_EQ_STR(items[i], exp[i]);
        }
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 1);
        EXPECT_EQ_STR(argparse_getremargv(&ctx)[0], "./not-listed");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_list *inc = NULL;
        struct argparse_opt opts[] = {
            OPT_LIST('I', "include", "", &inc),
            OPT_END(),
        };
        char *argv[] = {"-I./b", "-I./a", "-I./c"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), 0);
        EXPECT_NOTNULL(inc);
        EXPECT_EQ_UINT(argparse_getlistsz(inc), 3);
        {
            const char *exp[] = {"./b", "./a", "./c"};
            char **items = argparse_getlist(inc);
            for (size_t i = 0; i < 3; i++)
                EXPECT_EQ_STR(items[i], exp[i]);
        }
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_list *inc = NULL;
        struct argparse_opt opts[] = {
            OPT_LIST('I', "include", "", &inc),
            OPT_END(),
        };
        char *argv[] = {"-I./dup", "-I./other", "-I./dup"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), 0);
        EXPECT_NOTNULL(inc);
        EXPECT_EQ_UINT(argparse_getlistsz(inc), 3);
        {
            const char *exp[] = {"./dup", "./other", "./dup"};
            char **items = argparse_getlist(inc);
            for (size_t i = 0; i < 3; i++)
                EXPECT_EQ_STR(items[i], exp[i]);
        }
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_list *inc = NULL;
        struct argparse_list *lib = NULL;
        struct argparse_opt opts[] = {
            OPT_LIST('I', "include", "", &inc),
            OPT_LIST('L', "library", "", &lib),
            OPT_END(),
        };
        char *argv[] = {"-I./inc", "-L./lib1", "-I./src", "-L./lib2"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 4, argv), 0);
        EXPECT_NOTNULL(inc);
        EXPECT_NOTNULL(lib);
        EXPECT_EQ_UINT(argparse_getlistsz(inc), 2);
        EXPECT_EQ_UINT(argparse_getlistsz(lib), 2);
        {
            const char *expi[] = {"./inc", "./src"};
            const char *expl[] = {"./lib1", "./lib2"};
            char **itemsi = argparse_getlist(inc);
            char **itemsl = argparse_getlist(lib);
            for (size_t i = 0; i < 2; i++) {
                EXPECT_EQ_STR(itemsi[i], expi[i]);
                EXPECT_EQ_STR(itemsl[i], expl[i]);
            }
        }
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_list *inc = NULL;
        struct argparse_opt opts[] = {
            OPT_LIST('I', "include", "", &inc),
            OPT_END(),
        };
        char *argv[] = {"-I./here", "--", "-I./after", "pos"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 4, argv), 0);
        EXPECT_NOTNULL(inc);
        EXPECT_EQ_UINT(argparse_getlistsz(inc), 1);
        {
            const char *exp[] = {"./here"};
            char **items = argparse_getlist(inc);
            for (size_t i = 0; i < 1; i++)
                EXPECT_EQ_STR(items[i], exp[i]);
        }
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 2);
        EXPECT_EQ_STR(argparse_getremargv(&ctx)[0], "-I./after");
        EXPECT_EQ_STR(argparse_getremargv(&ctx)[1], "pos");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_list *inc = NULL;
        struct argparse_opt opts[] = {
            OPT_DECL(_OPT_LIST, 'I', "include", "", &inc, OPT_REQUIRED,
                     list_cb),
            OPT_END(),
        };
        char *argv[] = {"-I./a", "-I./b"};

        list_cb_count = 0;
        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_NOTNULL(inc);
        EXPECT_EQ_UINT(argparse_getlistsz(inc), 2);
        {
            const char *exp[] = {"./a", "./b"};
            char **items = argparse_getlist(inc);
            for (size_t i = 0; i < 2; i++)
                EXPECT_EQ_STR(items[i], exp[i]);
        }
        EXPECT_EQ_INT(list_cb_count, 2);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_list *inc = NULL;
        struct argparse_opt opts[] = {
            OPT_LIST('I', "include", "", &inc),
            OPT_END(),
        };
        char *argv[] = {"-I"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), -1);
        EXPECT_NULL(inc);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_list *inc = NULL;
        struct argparse_opt opts[] = {
            OPT_LIST('I', "include", "", &inc),
            OPT_END(),
        };
        char *argv[] = {"--include"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), -1);
        EXPECT_NULL(inc);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_list *inc = NULL;
        struct argparse_opt opts[] = {
            OPT_LIST('I', "include", "", &inc),
            OPT_END(),
        };
        char *argv[] = {"-X", "-I./x"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), -1);
        EXPECT_NULL(inc);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_list *inc = NULL;
        struct argparse_opt opts[] = {
            OPT_LIST('I', "include", "", &inc),
            OPT_END(),
        };
        char *argv[] = {"--unknown", "-I./ok"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        argparse_setflags(&ctx, ARG_IGNORE);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_NOTNULL(inc);
        EXPECT_EQ_UINT(argparse_getlistsz(inc), 1);
        {
            const char *exp[] = {"./ok"};
            char **items = argparse_getlist(inc);
            for (size_t i = 0; i < 1; i++)
                EXPECT_EQ_STR(items[i], exp[i]);
        }
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_list *inc = NULL;
        struct argparse_opt opts[] = {
            OPT_LIST('I', "include", "", &inc),
            OPT_END(),
        };
        char *argv[] = {"pos1", "pos2"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_NULL(inc);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 2);
        EXPECT_EQ_STR(argparse_getremargv(&ctx)[0], "pos1");
        EXPECT_EQ_STR(argparse_getremargv(&ctx)[1], "pos2");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_list *inc = NULL;
        struct argparse_opt opts[] = {
            OPT_LIST('I', "include", "", &inc),
            OPT_END(),
        };
        char *argv[] = {"-I./only"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_NOTNULL(inc);
        EXPECT_EQ_UINT(argparse_getlistsz(inc), 1);
        {
            const char *exp[] = {"./only"};
            char **items = argparse_getlist(inc);
            for (size_t i = 0; i < 1; i++)
                EXPECT_EQ_STR(items[i], exp[i]);
        }
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_list *inc = NULL;
        struct argparse_opt opts[] = {
            OPT_LIST('I', "include", "", &inc),
            OPT_END(),
        };
        char *argv[] = {"-I./with space", "-I./tab\tok"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_NOTNULL(inc);
        EXPECT_EQ_UINT(argparse_getlistsz(inc), 2);
        {
            const char *exp[] = {"./with space", "./tab\tok"};
            char **items = argparse_getlist(inc);
            for (size_t i = 0; i < 2; i++)
                EXPECT_EQ_STR(items[i], exp[i]);
        }
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_list *inc = NULL;
        struct argparse_opt opts[] = {
            OPT_LIST('I', "include", "", &inc),
            OPT_END(),
        };
        char empty[] = "";
        char *argv[] = {"-I", empty, "-I./x"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), 0);
        EXPECT_NOTNULL(inc);
        EXPECT_EQ_UINT(argparse_getlistsz(inc), 2);
        {
            const char *exp[] = {"", "./x"};
            char **items = argparse_getlist(inc);
            for (size_t i = 0; i < 2; i++)
                EXPECT_EQ_STR(items[i], exp[i]);
        }
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_list *inc = NULL;
        struct argparse_opt opts[] = {
            OPT_LIST('I', "include", "", &inc),
            OPT_END(),
        };

        EXPECT_EQ_INT(argparse_parse(NULL, 1, NULL), -1);

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 0, NULL), 0);
        EXPECT_NULL(inc);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }
}

static int edge_cb_count = 0;
static int edge_cb_seen = 0;

static void edge_int_cb(struct argparse *ctx, struct argparse_opt *opt)
{
    (void)ctx;
    edge_cb_count++;
    if (opt && opt->dest)
        edge_cb_seen = *(int *)opt->dest;
}

UTEST_CASE(edge)
{
    {
        struct argparse ctx;
        int n = 7;
        int min = 0;
        struct argparse_opt opts[] = {
            OPT_INT('n', "num", "", &n, OPT_OPTIONAL),
            OPT_INT('m', "min", "", &min, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-n", "--min", "3"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), 0);
        EXPECT_EQ_INT(n, 7);
        EXPECT_EQ_INT(min, 3);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        EXPECT_EQ_PTR(argparse_getremargv(&ctx), NULL);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int n = 7;
        struct argparse_opt opts[] = {
            OPT_INT('n', "num", "", &n, OPT_OPTIONAL),
            OPT_END(),
        };
        char empty[] = "";
        char *argv[] = {"-n", empty};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_EQ_INT(n, 7);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 1);
        EXPECT_NOTNULL(argparse_getremargv(&ctx));
        EXPECT_EQ_STR(argparse_getremargv(&ctx)[0], "");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int n = 9;
        struct argparse_opt opts[] = {
            OPT_INT('n', "num", "", &n, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-n", "abc"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        argparse_setflags(&ctx, ARG_IGNORE);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), -1);
        EXPECT_EQ_INT(n, 9);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        bool aflag = false;
        bool bflag = false;
        struct argparse_opt opts[] = {
            OPT_BOOL('a', "all", "", &aflag),
            OPT_BOOL('b', "binary", "", &bflag),
            OPT_END(),
        };
        char *argv[] = {"-abz"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), -1);
        EXPECT_TRUE(aflag);
        EXPECT_TRUE(bflag);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        bool aflag = false;
        bool bflag = false;
        struct argparse_opt opts[] = {
            OPT_BOOL('a', "all", "", &aflag),
            OPT_BOOL('b', "binary", "", &bflag),
            OPT_END(),
        };
        char *argv[] = {"-abz"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        argparse_setflags(&ctx, ARG_IGNORE);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_TRUE(aflag);
        EXPECT_TRUE(bflag);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        EXPECT_EQ_PTR(argparse_getremargv(&ctx), NULL);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_list *inc = NULL;
        struct argparse_opt opts[] = {
            OPT_LIST('I', "include", "", &inc),
            OPT_END(),
        };
        char *argv[] = {"-I", "-notanoption"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_NOTNULL(inc);
        EXPECT_EQ_UINT(argparse_getlistsz(inc), 1);
        EXPECT_NOTNULL(argparse_getlist(inc));
        EXPECT_EQ_STR(argparse_getlist(inc)[0], "-notanoption");
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        EXPECT_EQ_PTR(argparse_getremargv(&ctx), NULL);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_list *inc = NULL;
        struct argparse_opt opts[] = {
            OPT_LIST('I', "include", "", &inc),
            OPT_END(),
        };
        char *argv[] = {"-I-notanoption"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_NOTNULL(inc);
        EXPECT_EQ_UINT(argparse_getlistsz(inc), 1);
        EXPECT_NOTNULL(argparse_getlist(inc));
        EXPECT_EQ_STR(argparse_getlist(inc)[0], "-notanoption");
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        EXPECT_EQ_PTR(argparse_getremargv(&ctx), NULL);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int min = 0;
        struct argparse_opt opts[] = {
            OPT_INT('m', "min", "", &min, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--unknown=5", "--min", "3"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        argparse_setflags(&ctx, ARG_IGNORE);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), 0);
        EXPECT_EQ_INT(min, 3);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        EXPECT_EQ_PTR(argparse_getremargv(&ctx), NULL);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int n = 0;
        struct argparse_opt opts[] = {
            OPT_INT('n', "num", "", &n, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-n", "-5"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_EQ_INT(n, -5);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        EXPECT_EQ_PTR(argparse_getremargv(&ctx), NULL);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int n = 42;
        struct argparse_opt opts[] = {
            OPT_INT('n', "num", "", &n, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--num="};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), -1);
        EXPECT_EQ_INT(n, 42);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int n = 7;
        struct argparse_opt opts[] = {
            OPT_INT('n', "num", "", &n, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"--num=", "pos1"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_EQ_INT(n, 7);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 1);
        EXPECT_NOTNULL(argparse_getremargv(&ctx));
        EXPECT_EQ_STR(argparse_getremargv(&ctx)[0], "pos1");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int n = 0;
        bool aflag = false;
        struct argparse_opt opts[] = {
            OPT_INT('n', "num", "", &n, OPT_REQUIRED),
            OPT_BOOL('a', "all", "", &aflag),
            OPT_END(),
        };
        char *argv[] = {"-n", "1", "--", "-a", "-n", "2", "file"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 7, argv), 0);
        EXPECT_EQ_INT(n, 1);
        EXPECT_FALSE(aflag);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 4);
        EXPECT_NOTNULL(argparse_getremargv(&ctx));
        EXPECT_EQ_STR(argparse_getremargv(&ctx)[0], "-a");
        EXPECT_EQ_STR(argparse_getremargv(&ctx)[1], "-n");
        EXPECT_EQ_STR(argparse_getremargv(&ctx)[2], "2");
        EXPECT_EQ_STR(argparse_getremargv(&ctx)[3], "file");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_opt opts[] = {OPT_END()};
        char *argv[] = {"--unknown=5", "file1", "-x"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        argparse_setflags(&ctx, ARG_IGNORE);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), 0);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 1);
        EXPECT_NOTNULL(argparse_getremargv(&ctx));
        EXPECT_EQ_STR(argparse_getremargv(&ctx)[0], "file1");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int n = 7;
        int min = 0;
        struct argparse_opt opts[] = {
            OPT_DECL(_OPT_INT, 'n', "num", "", &n, OPT_OPTIONAL, edge_int_cb),
            OPT_INT('m', "min", "", &min, OPT_REQUIRED),
            OPT_END(),
        };

        edge_cb_count = 0;
        edge_cb_seen = 0;
        char *argv[] = {"-n", "--min", "3"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), 0);
        EXPECT_EQ_INT(n, 7);
        EXPECT_EQ_INT(min, 3);
        EXPECT_EQ_INT(edge_cb_count, 1);
        EXPECT_EQ_INT(edge_cb_seen, 7);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int n = 9;
        struct argparse_opt opts[] = {
            OPT_DECL(_OPT_INT, 'n', "num", "", &n, OPT_REQUIRED, edge_int_cb),
            OPT_END(),
        };
        char *argv[] = {"-n", "abc"};

        edge_cb_count = 0;
        edge_cb_seen = 0;
        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), -1);
        EXPECT_EQ_INT(n, 9);
        EXPECT_EQ_INT(edge_cb_count, 0);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int n = 5;
        struct argparse_opt opts[] = {
            OPT_INT('n', "num", "", &n, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"-n", "-z"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), -1);
        EXPECT_EQ_INT(n, 5);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int n = 5;
        struct argparse_opt opts[] = {
            OPT_INT('n', "num", "", &n, OPT_OPTIONAL),
            OPT_END(),
        };
        char *argv[] = {"-n", "-z"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        argparse_setflags(&ctx, ARG_IGNORE);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_EQ_INT(n, 5);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        EXPECT_EQ_PTR(argparse_getremargv(&ctx), NULL);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        bool a = false;
        bool b = false;
        int n = 0;
        struct argparse_opt opts[] = {
            OPT_BOOL('a', "all", "", &a),
            OPT_BOOL('b', "bin", "", &b),
            OPT_INT('n', "num", "", &n, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-abn5"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_TRUE(a);
        EXPECT_TRUE(b);
        EXPECT_EQ_INT(n, 5);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        EXPECT_EQ_PTR(argparse_getremargv(&ctx), NULL);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        bool a = false;
        int n = 1;
        struct argparse_opt opts[] = {
            OPT_BOOL('a', "all", "", &a),
            OPT_INT('n', "num", "", &n, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-an"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), -1);
        EXPECT_TRUE(a);
        EXPECT_EQ_INT(n, 1);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        bool a = false;
        bool b = false;
        bool c = false;
        struct argparse_opt opts[] = {
            OPT_BOOL('a', "all", "", &a),
            OPT_BOOL('b', "bin", "", &b),
            OPT_BOOL('c', "check", "", &c),
            OPT_END(),
        };
        char *argv[] = {"-abzc"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        argparse_setflags(&ctx, ARG_IGNORE);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_TRUE(a);
        EXPECT_TRUE(b);
        EXPECT_TRUE(c);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        EXPECT_EQ_PTR(argparse_getremargv(&ctx), NULL);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int min = 0;
        struct argparse_opt opts[] = {
            OPT_INT('m', "min", "", &min, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--unknown", "--min", "3"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        argparse_setflags(&ctx, ARG_IGNORE);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), 0);
        EXPECT_EQ_INT(min, 3);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        EXPECT_EQ_PTR(argparse_getremargv(&ctx), NULL);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_list *inc = NULL;
        int n = 0;
        struct argparse_opt opts[] = {
            OPT_LIST('I', "include", "", &inc),
            OPT_INT('n', "num", "", &n, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"-I", "-n7", "file"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), 0);
        EXPECT_EQ_UINT(argparse_getlistsz(inc), 1);
        EXPECT_EQ_STR(argparse_getlist(inc)[0], "-n7");
        EXPECT_EQ_INT(n, 0);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 1);
        EXPECT_EQ_STR(argparse_getremargv(&ctx)[0], "file");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_list *inc = NULL;
        int n = 0;
        struct argparse_opt opts[] = {
            OPT_LIST('I', "include", "", &inc),
            OPT_INT('n', "num", "", &n, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--include=-n7", "--num", "3"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), 0);
        EXPECT_EQ_UINT(argparse_getlistsz(inc), 1);
        EXPECT_EQ_STR(argparse_getlist(inc)[0], "-n7");
        EXPECT_EQ_INT(n, 3);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        EXPECT_EQ_PTR(argparse_getremargv(&ctx), NULL);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_opt opts[] = {OPT_END()};
        char *argv[] = {"-", "file"};

        /* a lone "-" is positional, usually meaning stdin */
        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), 0);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 2);
        EXPECT_EQ_STR(argparse_getremargv(&ctx)[0], "-");
        EXPECT_EQ_STR(argparse_getremargv(&ctx)[1], "file");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        int n = 2;
        struct argparse_opt opts[] = {
            OPT_INT('n', "num", "", &n, OPT_REQUIRED),
            OPT_END(),
        };
        char *argv[] = {"--", "-n", "5"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), 0);
        EXPECT_EQ_INT(n, 2);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 2);
        EXPECT_EQ_STR(argparse_getremargv(&ctx)[0], "-n");
        EXPECT_EQ_STR(argparse_getremargv(&ctx)[1], "5");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_list *inc = NULL;
        struct argparse_opt opts[] = {
            OPT_LIST('I', "include", "", &inc),
            OPT_END(),
        };
        char *argv[] = {"-I", "--", "file"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), 0);
        EXPECT_EQ_UINT(argparse_getlistsz(inc), 1);
        EXPECT_EQ_STR(argparse_getlist(inc)[0], "--");
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 1);
        EXPECT_EQ_STR(argparse_getremargv(&ctx)[0], "file");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        bool dummy = false;
        struct argparse_opt opts[] = {
            OPT_BOOL('a', "all", "", &dummy),
            OPT_END(),
        };
        EXPECT_EQ_INT(argparse_init(NULL, opts, NULL), -1);
    }

    {
        struct argparse ctx;
        EXPECT_EQ_INT(argparse_init(&ctx, NULL, NULL), -1);
    }

    {
        argparse_fini(NULL);
    }

    {
        struct argparse ctx;
        bool aflag = false;
        struct argparse_opt opts[] = {
            OPT_BOOL('a', "all", "", &aflag),
            OPT_END(),
        };
        char *argv[] = {"-z", "-a"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        argparse_setflags(&ctx, ARG_IGNORE);
        argparse_clrflags(&ctx, ARG_IGNORE);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv), -1);
        EXPECT_FALSE(aflag);
        EXPECT_NE_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        bool aflag = false;
        struct argparse_opt opts[] = {
            OPT_GROUP("group"),
            OPT_BOOL('a', "all", "", &aflag),
            OPT_END(),
        };
        char *argv[] = {"-a"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_TRUE(aflag);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_opt opts[] = {OPT_END()};
        char *argv1[] = {"--", "first"};
        char *argv2[] = {"second"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv1), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv2), 0);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 2);
        EXPECT_EQ_STR(argparse_getremargv(&ctx)[0], "first");
        EXPECT_EQ_STR(argparse_getremargv(&ctx)[1], "second");
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_opt opts[] = {OPT_END()};
        char *argv[] = {"--"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), 0);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        EXPECT_EQ_PTR(argparse_getremargv(&ctx), NULL);
        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }
}

UTEST_CASE(gcc)
{
    {
        struct argparse ctx;
        bool cflag = false;
        bool gflag = false;
        bool vflag = false;
        bool gcsec = false;
        int optlevel = -1;
        int num = -1;
        long longnum = -1;
        double ratio = 0.0;
        char *define = NULL;
        char *out = NULL;
        char *std = NULL;
        char *sysroot = NULL;
        struct argparse_list *inc = NULL;
        struct argparse_list *libpaths = NULL;
        struct argparse_list *libs = NULL;

        struct argparse_opt opts[] = {
            OPT_BOOL('c', "compile-only", "", &cflag),
            OPT_BOOL('g', "debug", "", &gflag),
            OPT_BOOL('v', "verbose", "", &vflag),
            OPT_BOOL('q', "gc-sections", "", &gcsec),
            OPT_INT('O', "opt-level", "", &optlevel, OPT_REQUIRED),
            OPT_INT('n', "num", "", &num, OPT_OPTIONAL),
            OPT_LONG('z', "long-num", "", &longnum, OPT_REQUIRED),
            OPT_DOUBLE('r', "ratio", "", &ratio, OPT_REQUIRED),
            OPT_STR('D', "define", "", &define, OPT_REQUIRED),
            OPT_STR('o', "output", "", &out, OPT_REQUIRED),
            OPT_STR('s', "std", "", &std, OPT_REQUIRED),
            OPT_STR('y', "sysroot", "", &sysroot, OPT_REQUIRED),
            OPT_LIST('I', "include", "", &inc),
            OPT_LIST('L', "libpath", "", &libpaths),
            OPT_LIST('l', "library", "", &libs),
            OPT_END(),
        };

        char *argv[100];
        const char *exprem[100];
        int argc = 0;
        int expc = 0;

        argv[argc++] = "-cXg";
        argv[argc++] = "-O2";
        argv[argc++] = "-v";
        argv[argc++] = "-Z";
        argv[argc++] = "--gc-sections";
        argv[argc++] = "-n7";
        argv[argc++] = "-DNAME=VALUE";
        argv[argc++] = "-o";
        argv[argc++] = "out.o";
        argv[argc++] = "-I./inc1";
        argv[argc++] = "-I";
        argv[argc++] = "./inc2";
        argv[argc++] = "-I";
        argv[argc++] = "-notaninclude";
        argv[argc++] = "--std=gnu11";
        argv[argc++] = "--sysroot";
        argv[argc++] = "/sysroot";
        argv[argc++] = "--ratio=0.75";
        argv[argc++] = "--long-num=123456789";
        argv[argc++] = "--unknown-long";
        argv[argc++] = "-L./lib1";
        argv[argc++] = "-L";
        argv[argc++] = "./lib2";
        argv[argc++] = "-lm";
        argv[argc++] = "-lstdc++";
        argv[argc++] = "main.c";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "util.c";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "extra.c";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "--";
        argv[argc++] = "-Wunknown";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "--fake-long";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "after1.c";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "-";
        exprem[expc++] = argv[argc - 1];

        while (argc < 70) {
            argv[argc++] = "pos.c";
            exprem[expc++] = argv[argc - 1];
        }

        EXPECT_EQ_INT(argc, 70);
        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        argparse_setflags(&ctx, ARG_IGNORE);
        EXPECT_EQ_INT(argparse_parse(&ctx, argc, argv), 0);
        EXPECT_TRUE(cflag);
        EXPECT_TRUE(gflag);
        EXPECT_TRUE(vflag);
        EXPECT_TRUE(gcsec);
        EXPECT_EQ_INT(optlevel, 2);
        EXPECT_EQ_INT(num, 7);
        EXPECT_EQ_INT(longnum, 123456789);
        EXPECT_EQ_DOUBLE(ratio, 0.75);
        EXPECT_NOTNULL(define);
        EXPECT_EQ_STR(define, "NAME=VALUE");
        EXPECT_NOTNULL(out);
        EXPECT_EQ_STR(out, "out.o");
        EXPECT_NOTNULL(std);
        EXPECT_EQ_STR(std, "gnu11");
        EXPECT_NOTNULL(sysroot);
        EXPECT_EQ_STR(sysroot, "/sysroot");

        EXPECT_NOTNULL(inc);
        EXPECT_EQ_UINT(argparse_getlistsz(inc), 3);
        {
            char **items = argparse_getlist(inc);
            EXPECT_EQ_STR(items[0], "./inc1");
            EXPECT_EQ_STR(items[1], "./inc2");
            EXPECT_EQ_STR(items[2], "-notaninclude");
        }

        EXPECT_NOTNULL(libpaths);
        EXPECT_EQ_UINT(argparse_getlistsz(libpaths), 2);
        {
            char **items = argparse_getlist(libpaths);
            EXPECT_EQ_STR(items[0], "./lib1");
            EXPECT_EQ_STR(items[1], "./lib2");
        }

        EXPECT_NOTNULL(libs);
        EXPECT_EQ_UINT(argparse_getlistsz(libs), 2);
        {
            char **items = argparse_getlist(libs);
            EXPECT_EQ_STR(items[0], "m");
            EXPECT_EQ_STR(items[1], "stdc++");
        }

        EXPECT_EQ_UINT(argparse_getremargc(&ctx), (unsigned)expc);
        char **remv = argparse_getremargv(&ctx);
        EXPECT_NOTNULL(remv);
        for (size_t i = 0; i < (size_t)expc; i++)
            EXPECT_EQ_STR(remv[i], exprem[i]);

        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        bool cflag = false;
        bool gflag = false;
        bool vflag = false;
        bool gcsec = false;
        int optlevel = -1;
        int num = -1;
        long longnum = -1;
        double ratio = 0.0;
        char *define = NULL;
        char *out = NULL;
        char *std = NULL;
        char *sysroot = NULL;
        struct argparse_list *inc = NULL;
        struct argparse_list *libpaths = NULL;
        struct argparse_list *libs = NULL;

        struct argparse_opt opts[] = {
            OPT_BOOL('c', "compile-only", "", &cflag),
            OPT_BOOL('g', "debug", "", &gflag),
            OPT_BOOL('v', "verbose", "", &vflag),
            OPT_BOOL('q', "gc-sections", "", &gcsec),
            OPT_INT('O', "opt-level", "", &optlevel, OPT_REQUIRED),
            OPT_INT('n', "num", "", &num, OPT_OPTIONAL),
            OPT_LONG('z', "long-num", "", &longnum, OPT_REQUIRED),
            OPT_DOUBLE('r', "ratio", "", &ratio, OPT_REQUIRED),
            OPT_STR('D', "define", "", &define, OPT_REQUIRED),
            OPT_STR('o', "output", "", &out, OPT_REQUIRED),
            OPT_STR('s', "std", "", &std, OPT_REQUIRED),
            OPT_STR('y', "sysroot", "", &sysroot, OPT_REQUIRED),
            OPT_LIST('I', "include", "", &inc),
            OPT_LIST('L', "libpath", "", &libpaths),
            OPT_LIST('l', "library", "", &libs),
            OPT_END(),
        };

        char *argv[120];
        const char *exprem[120];
        int argc = 0;
        int expc = 0;
        int target = 100;

        argv[argc++] = "-cg";
        argv[argc++] = "Xjunk";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "-O3";
        argv[argc++] = "-n";
        argv[argc++] = "8";
        argv[argc++] = "-v";
        argv[argc++] = "--gc-sections";
        argv[argc++] = "-DDEBUG=1";
        argv[argc++] = "-o";
        argv[argc++] = "out2.o";
        argv[argc++] = "-I./inc1";
        argv[argc++] = "-I";
        argv[argc++] = "./inc2";
        argv[argc++] = "--include=./inc3";
        argv[argc++] = "--include";
        argv[argc++] = "./inc4";
        argv[argc++] = "-I";
        argv[argc++] = "-notaninclude2";
        argv[argc++] = "--std=gnu99";
        argv[argc++] = "--sysroot=/opt/sysroot";
        argv[argc++] = "--ratio=1.25";
        argv[argc++] = "--long-num=987654321";
        argv[argc++] = "-L./libA";
        argv[argc++] = "-L";
        argv[argc++] = "./libB";
        argv[argc++] = "-lm";
        argv[argc++] = "-lstdc++";
        argv[argc++] = "--unknown-long";
        argv[argc++] = "--unknown-long2";

        argv[argc++] = "main2.c";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "util2.c";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "extra2.c";
        exprem[expc++] = argv[argc - 1];

        argv[argc++] = "--";
        argv[argc++] = "-Wunknown2";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "--fake-long2";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "-n9";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "after2.c";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "-";
        exprem[expc++] = argv[argc - 1];

        while (argc < target) {
            argv[argc++] = "pos2.c";
            exprem[expc++] = argv[argc - 1];
        }

        EXPECT_EQ_INT(argc, target);
        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        argparse_setflags(&ctx, ARG_IGNORE);
        EXPECT_EQ_INT(argparse_parse(&ctx, argc, argv), 0);

        EXPECT_TRUE(cflag);
        EXPECT_TRUE(gflag);
        EXPECT_TRUE(vflag);
        EXPECT_TRUE(gcsec);
        EXPECT_EQ_INT(optlevel, 3);
        EXPECT_EQ_INT(num, 8);
        EXPECT_EQ_INT(longnum, 987654321);
        EXPECT_EQ_DOUBLE(ratio, 1.25);
        EXPECT_NOTNULL(define);
        EXPECT_EQ_STR(define, "DEBUG=1");
        EXPECT_NOTNULL(out);
        EXPECT_EQ_STR(out, "out2.o");
        EXPECT_NOTNULL(std);
        EXPECT_EQ_STR(std, "gnu99");
        EXPECT_NOTNULL(sysroot);
        EXPECT_EQ_STR(sysroot, "/opt/sysroot");

        EXPECT_NOTNULL(inc);
        EXPECT_EQ_UINT(argparse_getlistsz(inc), 5);
        {
            char **items = argparse_getlist(inc);
            EXPECT_EQ_STR(items[0], "./inc1");
            EXPECT_EQ_STR(items[1], "./inc2");
            EXPECT_EQ_STR(items[2], "./inc3");
            EXPECT_EQ_STR(items[3], "./inc4");
            EXPECT_EQ_STR(items[4], "-notaninclude2");
        }

        EXPECT_NOTNULL(libpaths);
        EXPECT_EQ_UINT(argparse_getlistsz(libpaths), 2);
        {
            char **items = argparse_getlist(libpaths);
            EXPECT_EQ_STR(items[0], "./libA");
            EXPECT_EQ_STR(items[1], "./libB");
        }

        EXPECT_NOTNULL(libs);
        EXPECT_EQ_UINT(argparse_getlistsz(libs), 2);
        {
            char **items = argparse_getlist(libs);
            EXPECT_EQ_STR(items[0], "m");
            EXPECT_EQ_STR(items[1], "stdc++");
        }

        EXPECT_EQ_UINT(argparse_getremargc(&ctx), (unsigned)expc);
        char **remv = argparse_getremargv(&ctx);
        EXPECT_NOTNULL(remv);
        for (size_t i = 0; i < (size_t)expc; i++)
            EXPECT_EQ_STR(remv[i], exprem[i]);

        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }
}

UTEST_CASE(as)
{
    {
        struct argparse ctx;
        bool gflag = false;
        bool xflag = false;
        int pass = -1;
        long longoff = -1;
        double scale = 0.0;
        char *out = NULL;
        char *target = NULL;
        struct argparse_list *inc = NULL;
        struct argparse_list *defines = NULL;
        struct argparse_list *sections = NULL;

        struct argparse_opt opts[] = {
            OPT_BOOL('g', "debug", "", &gflag),
            OPT_BOOL('x', "xray", "", &xflag),
            OPT_INT('p', "pass", "", &pass, OPT_REQUIRED),
            OPT_LONG('o', "offset", "", &longoff, OPT_REQUIRED),
            OPT_DOUBLE('s', "scale", "", &scale, OPT_REQUIRED),
            OPT_STR('O', "output", "", &out, OPT_REQUIRED),
            OPT_STR('t', "target", "", &target, OPT_REQUIRED),
            OPT_LIST('I', "include", "", &inc),
            OPT_LIST('D', "define", "", &defines),
            OPT_LIST('e', "section", "", &sections),
            OPT_END(),
        };

        char *argv[100];
        const char *exprem[100];
        int argc = 0;
        int expc = 0;

        argv[argc++] = "-g";
        argv[argc++] = "-x";
        argv[argc++] = "-p1";
        argv[argc++] = "-O";
        argv[argc++] = "asout.o";
        argv[argc++] = "--target=arm-linux-gnueabihf";
        argv[argc++] = "--offset=4096";
        argv[argc++] = "--scale=0.5";
        argv[argc++] = "-I./inc1";
        argv[argc++] = "-I";
        argv[argc++] = "./inc2";
        argv[argc++] = "-I";
        argv[argc++] = "-notaninclude";
        argv[argc++] = "-DFOO=1";
        argv[argc++] = "-DDEBUG=1";
        argv[argc++] = "--section=.text";
        argv[argc++] = "--section";
        argv[argc++] = ".data";
        argv[argc++] = "--unknown-as";

        argv[argc++] = "code1.s";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "code2.s";
        exprem[expc++] = argv[argc - 1];

        argv[argc++] = "--";
        argv[argc++] = "-h";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "--fake-as";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "after1.s";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "-";
        exprem[expc++] = argv[argc - 1];

        while (argc < 70) {
            argv[argc++] = "pos.s";
            exprem[expc++] = argv[argc - 1];
        }

        EXPECT_EQ_INT(argc, 70);
        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        argparse_setflags(&ctx, ARG_IGNORE);
        EXPECT_EQ_INT(argparse_parse(&ctx, argc, argv), 0);
        EXPECT_TRUE(gflag);
        EXPECT_TRUE(xflag);
        EXPECT_EQ_INT(pass, 1);
        EXPECT_EQ_INT(longoff, 4096);
        EXPECT_EQ_DOUBLE(scale, 0.5);
        EXPECT_NOTNULL(out);
        EXPECT_EQ_STR(out, "asout.o");
        EXPECT_NOTNULL(target);
        EXPECT_EQ_STR(target, "arm-linux-gnueabihf");

        EXPECT_NOTNULL(inc);
        EXPECT_EQ_UINT(argparse_getlistsz(inc), 3);
        {
            char **items = argparse_getlist(inc);
            EXPECT_EQ_STR(items[0], "./inc1");
            EXPECT_EQ_STR(items[1], "./inc2");
            EXPECT_EQ_STR(items[2], "-notaninclude");
        }

        EXPECT_NOTNULL(defines);
        EXPECT_EQ_UINT(argparse_getlistsz(defines), 2);
        {
            char **items = argparse_getlist(defines);
            EXPECT_EQ_STR(items[0], "FOO=1");
            EXPECT_EQ_STR(items[1], "DEBUG=1");
        }

        EXPECT_NOTNULL(sections);
        EXPECT_EQ_UINT(argparse_getlistsz(sections), 2);
        {
            char **items = argparse_getlist(sections);
            EXPECT_EQ_STR(items[0], ".text");
            EXPECT_EQ_STR(items[1], ".data");
        }

        EXPECT_EQ_UINT(argparse_getremargc(&ctx), (unsigned)expc);
        char **remv = argparse_getremargv(&ctx);
        EXPECT_NOTNULL(remv);
        for (size_t i = 0; i < (size_t)expc; i++)
            EXPECT_EQ_STR(remv[i], exprem[i]);

        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        bool gflag = false;
        bool xflag = false;
        int pass = -1;
        long longoff = -1;
        double scale = 0.0;
        char *out = NULL;
        char *target = NULL;
        struct argparse_list *inc = NULL;
        struct argparse_list *defines = NULL;
        struct argparse_list *sections = NULL;

        struct argparse_opt opts[] = {
            OPT_BOOL('g', "debug", "", &gflag),
            OPT_BOOL('x', "xray", "", &xflag),
            OPT_INT('p', "pass", "", &pass, OPT_REQUIRED),
            OPT_LONG('o', "offset", "", &longoff, OPT_REQUIRED),
            OPT_DOUBLE('s', "scale", "", &scale, OPT_REQUIRED),
            OPT_STR('O', "output", "", &out, OPT_REQUIRED),
            OPT_STR('t', "target", "", &target, OPT_REQUIRED),
            OPT_LIST('I', "include", "", &inc),
            OPT_LIST('D', "define", "", &defines),
            OPT_LIST('e', "section", "", &sections),
            OPT_END(),
        };

        char *argv[160];
        const char *exprem[160];
        int argc = 0;
        int expc = 0;
        int argc_target = 100;

        argv[argc++] = "-gx";
        argv[argc++] = "-p";
        argv[argc++] = "2";
        argv[argc++] = "-O";
        argv[argc++] = "asout2.o";
        argv[argc++] = "--target";
        argv[argc++] = "x86_64-linux-gnu";
        argv[argc++] = "--offset=8192";
        argv[argc++] = "--scale=1.25";
        argv[argc++] = "-I./inc1";
        argv[argc++] = "-I";
        argv[argc++] = "./inc2";
        argv[argc++] = "--include=./inc3";
        argv[argc++] = "-I";
        argv[argc++] = "-notaninclude2";
        argv[argc++] = "-DFLAG=ON";
        argv[argc++] = "-DLEVEL=3";
        argv[argc++] = "-DNAME=VALUE";
        argv[argc++] = "--section=.rodata";
        argv[argc++] = "--section";
        argv[argc++] = ".bss";
        argv[argc++] = "--unknown-as";
        argv[argc++] = "--unknown-as2";

        argv[argc++] = "code3.s";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "code4.s";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "code5.s";
        exprem[expc++] = argv[argc - 1];

        argv[argc++] = "--";
        argv[argc++] = "-p";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "9";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "--fake-as2";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "after2.s";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "-";
        exprem[expc++] = argv[argc - 1];

        while (argc < argc_target) {
            argv[argc++] = "pos2.s";
            exprem[expc++] = argv[argc - 1];
        }

        EXPECT_EQ_INT(argc, argc_target);
        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        argparse_setflags(&ctx, ARG_IGNORE);
        EXPECT_EQ_INT(argparse_parse(&ctx, argc, argv), 0);

        EXPECT_TRUE(gflag);
        EXPECT_TRUE(xflag);
        EXPECT_EQ_INT(pass, 2);
        EXPECT_EQ_INT(longoff, 8192);
        EXPECT_EQ_DOUBLE(scale, 1.25);
        EXPECT_NOTNULL(out);
        EXPECT_EQ_STR(out, "asout2.o");
        EXPECT_NOTNULL(target);
        EXPECT_EQ_STR(target, "x86_64-linux-gnu");

        EXPECT_NOTNULL(inc);
        EXPECT_EQ_UINT(argparse_getlistsz(inc), 4);
        {
            char **items = argparse_getlist(inc);
            EXPECT_EQ_STR(items[0], "./inc1");
            EXPECT_EQ_STR(items[1], "./inc2");
            EXPECT_EQ_STR(items[2], "./inc3");
            EXPECT_EQ_STR(items[3], "-notaninclude2");
        }

        EXPECT_NOTNULL(defines);
        EXPECT_EQ_UINT(argparse_getlistsz(defines), 3);
        {
            char **items = argparse_getlist(defines);
            EXPECT_EQ_STR(items[0], "FLAG=ON");
            EXPECT_EQ_STR(items[1], "LEVEL=3");
            EXPECT_EQ_STR(items[2], "NAME=VALUE");
        }

        EXPECT_NOTNULL(sections);
        EXPECT_EQ_UINT(argparse_getlistsz(sections), 2);
        {
            char **items = argparse_getlist(sections);
            EXPECT_EQ_STR(items[0], ".rodata");
            EXPECT_EQ_STR(items[1], ".bss");
        }

        EXPECT_EQ_UINT(argparse_getremargc(&ctx), (unsigned)expc);
        char **remv = argparse_getremargv(&ctx);
        EXPECT_NOTNULL(remv);
        for (size_t i = 0; i < (size_t)expc; i++)
            EXPECT_EQ_STR(remv[i], exprem[i]);

        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }
}

UTEST_CASE(ld)
{
    {
        struct argparse ctx;
        bool gcsec = false;
        bool verbose = false;
        char *out = NULL;
        char *script = NULL;
        long entry = -1;
        double ratio = 0.0;
        struct argparse_list *libpaths = NULL;
        struct argparse_list *libs = NULL;
        char *mapfile = NULL;

        struct argparse_opt opts[] = {
            OPT_BOOL('g', "gc-sections", "", &gcsec),
            OPT_BOOL('v', "verbose", "", &verbose),
            OPT_STR('o', "output", "", &out, OPT_REQUIRED),
            OPT_STR('T', "script", "", &script, OPT_REQUIRED),
            OPT_LONG('e', "entry", "", &entry, OPT_REQUIRED),
            OPT_DOUBLE('r', "ratio", "", &ratio, OPT_REQUIRED),
            OPT_LIST('L', "libpath", "", &libpaths),
            OPT_LIST('l', "library", "", &libs),
            OPT_STR('m', "mapfile", "", &mapfile, OPT_REQUIRED),
            OPT_END(),
        };

        char *argv[100];
        const char *exprem[100];
        int argc = 0;
        int expc = 0;

        argv[argc++] = "-v";
        argv[argc++] = "--gc-sections";
        argv[argc++] = "-o";
        argv[argc++] = "a.out";
        argv[argc++] = "-T";
        argv[argc++] = "link.ld";
        argv[argc++] = "--entry=0x401000";
        argv[argc++] = "--ratio=0.5";
        argv[argc++] = "--mapfile=out.map";
        argv[argc++] = "-L./libA";
        argv[argc++] = "-L";
        argv[argc++] = "./libB";
        argv[argc++] = "-lm";
        argv[argc++] = "-lstdc++";
        argv[argc++] = "--unknown-ld";

        argv[argc++] = "crt1.o";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "main.o";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "util.o";
        exprem[expc++] = argv[argc - 1];

        argv[argc++] = "--";
        argv[argc++] = "-Wl,unknown";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "--fake-ld";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "after.ld";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "-";
        exprem[expc++] = argv[argc - 1];

        while (argc < 70) {
            argv[argc++] = "pos.o";
            exprem[expc++] = argv[argc - 1];
        }

        EXPECT_EQ_INT(argc, 70);
        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        argparse_setflags(&ctx, ARG_IGNORE);
        EXPECT_EQ_INT(argparse_parse(&ctx, argc, argv), 0);
        EXPECT_TRUE(gcsec);
        EXPECT_TRUE(verbose);
        EXPECT_NOTNULL(out);
        EXPECT_EQ_STR(out, "a.out");
        EXPECT_NOTNULL(script);
        EXPECT_EQ_STR(script, "link.ld");
        EXPECT_EQ_INT(entry, (long)0x401000);
        EXPECT_EQ_DOUBLE(ratio, 0.5);
        EXPECT_NOTNULL(mapfile);
        EXPECT_EQ_STR(mapfile, "out.map");

        EXPECT_NOTNULL(libpaths);
        EXPECT_EQ_UINT(argparse_getlistsz(libpaths), 2);
        {
            char **items = argparse_getlist(libpaths);
            EXPECT_EQ_STR(items[0], "./libA");
            EXPECT_EQ_STR(items[1], "./libB");
        }

        EXPECT_NOTNULL(libs);
        EXPECT_EQ_UINT(argparse_getlistsz(libs), 2);
        {
            char **items = argparse_getlist(libs);
            EXPECT_EQ_STR(items[0], "m");
            EXPECT_EQ_STR(items[1], "stdc++");
        }

        EXPECT_EQ_UINT(argparse_getremargc(&ctx), (unsigned)expc);
        char **remv = argparse_getremargv(&ctx);
        EXPECT_NOTNULL(remv);
        for (size_t i = 0; i < (size_t)expc; i++)
            EXPECT_EQ_STR(remv[i], exprem[i]);

        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        bool gcsec = false;
        bool verbose = false;
        char *out = NULL;
        char *script = NULL;
        long entry = -1;
        double ratio = 0.0;
        struct argparse_list *libpaths = NULL;
        struct argparse_list *libs = NULL;
        char *mapfile = NULL;

        struct argparse_opt opts[] = {
            OPT_BOOL('g', "gc-sections", "", &gcsec),
            OPT_BOOL('v', "verbose", "", &verbose),
            OPT_STR('o', "output", "", &out, OPT_REQUIRED),
            OPT_STR('T', "script", "", &script, OPT_REQUIRED),
            OPT_LONG('e', "entry", "", &entry, OPT_REQUIRED),
            OPT_DOUBLE('r', "ratio", "", &ratio, OPT_REQUIRED),
            OPT_LIST('L', "libpath", "", &libpaths),
            OPT_LIST('l', "library", "", &libs),
            OPT_STR('m', "mapfile", "", &mapfile, OPT_REQUIRED),
            OPT_END(),
        };

        char *argv[200];
        const char *exprem[200];
        int argc = 0;
        int expc = 0;
        int target = 100;

        argv[argc++] = "-vg";
        argv[argc++] = "-o";
        argv[argc++] = "link2";
        argv[argc++] = "--gc-sections";
        argv[argc++] = "-Tlink.ld";
        argv[argc++] = "--entry";
        argv[argc++] = "0x500000";
        argv[argc++] = "--ratio=1.25";
        argv[argc++] = "--mapfile";
        argv[argc++] = "out2.map";
        argv[argc++] = "-L./lib1";
        argv[argc++] = "-L";
        argv[argc++] = "./lib2";
        argv[argc++] = "-L";
        argv[argc++] = "-notalibpath";
        argv[argc++] = "-lm";
        argv[argc++] = "-lutil";
        argv[argc++] = "-lstdc++";
        argv[argc++] = "--unknown-ld";

        argv[argc++] = "crt2.o";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "main2.o";
        exprem[expc++] = argv[argc - 1];

        argv[argc++] = "--";
        argv[argc++] = "-m";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "999";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "--fake-ld2";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "-";
        exprem[expc++] = argv[argc - 1];

        while (argc < target) {
            argv[argc++] = "pos2.o";
            exprem[expc++] = argv[argc - 1];
        }

        EXPECT_EQ_INT(argc, target);
        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        argparse_setflags(&ctx, ARG_IGNORE);
        EXPECT_EQ_INT(argparse_parse(&ctx, argc, argv), 0);

        EXPECT_TRUE(gcsec);
        EXPECT_TRUE(verbose);
        EXPECT_NOTNULL(out);
        EXPECT_EQ_STR(out, "link2");
        EXPECT_NOTNULL(script);
        EXPECT_EQ_STR(script, "link.ld");
        EXPECT_EQ_INT(entry, (long)0x500000);
        EXPECT_EQ_DOUBLE(ratio, 1.25);
        EXPECT_NOTNULL(mapfile);
        EXPECT_EQ_STR(mapfile, "out2.map");

        EXPECT_NOTNULL(libpaths);
        EXPECT_EQ_UINT(argparse_getlistsz(libpaths), 3);
        {
            char **items = argparse_getlist(libpaths);
            EXPECT_EQ_STR(items[0], "./lib1");
            EXPECT_EQ_STR(items[1], "./lib2");
            EXPECT_EQ_STR(items[2], "-notalibpath");
        }

        EXPECT_NOTNULL(libs);
        EXPECT_EQ_UINT(argparse_getlistsz(libs), 3);
        {
            char **items = argparse_getlist(libs);
            EXPECT_EQ_STR(items[0], "m");
            EXPECT_EQ_STR(items[1], "util");
            EXPECT_EQ_STR(items[2], "stdc++");
        }

        EXPECT_EQ_UINT(argparse_getremargc(&ctx), (unsigned)expc);
        char **remv = argparse_getremargv(&ctx);
        EXPECT_NOTNULL(remv);
        for (size_t i = 0; i < (size_t)expc; i++)
            EXPECT_EQ_STR(remv[i], exprem[i]);

        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }
}

UTEST_CASE(readelf)
{
    {
        struct argparse ctx;
        bool hflag = false;
        bool sflag = false;
        bool rflag = false;
        bool wflag = false;
        int part = -1;
        long offset = -1;
        double scale = 0.0;
        char *out = NULL;
        struct argparse_list *sections = NULL;

        struct argparse_opt opts[] = {
            OPT_BOOL('h', "header", "", &hflag),
            OPT_BOOL('S', "sections", "", &sflag),
            OPT_BOOL('r', "relocations", "", &rflag),
            OPT_BOOL('W', "wide", "", &wflag),
            OPT_INT('p', "part", "", &part, OPT_REQUIRED),
            OPT_LONG('o', "offset", "", &offset, OPT_REQUIRED),
            OPT_DOUBLE('s', "scale", "", &scale, OPT_REQUIRED),
            OPT_STR('O', "output", "", &out, OPT_REQUIRED),
            OPT_LIST('e', "section", "", &sections),
            OPT_END(),
        };

        char *argv[100];
        const char *exprem[100];
        int argc = 0;
        int expc = 0;

        argv[argc++] = "-hSrW";
        argv[argc++] = "-p";
        argv[argc++] = "2";
        argv[argc++] = "--offset=64";
        argv[argc++] = "--scale=2.0";
        argv[argc++] = "-O";
        argv[argc++] = "readelf.out";
        argv[argc++] = "--section=.text";
        argv[argc++] = "--section";
        argv[argc++] = ".data";
        argv[argc++] = "--unknown-readelf";

        argv[argc++] = "a.out";
        exprem[expc++] = argv[argc - 1];

        argv[argc++] = "--";
        argv[argc++] = "-p";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "9";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "--fake-readelf";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "-";
        exprem[expc++] = argv[argc - 1];

        while (argc < 70) {
            argv[argc++] = "pos.elf";
            exprem[expc++] = argv[argc - 1];
        }

        EXPECT_EQ_INT(argc, 70);
        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        argparse_setflags(&ctx, ARG_IGNORE);
        EXPECT_EQ_INT(argparse_parse(&ctx, argc, argv), 0);
        EXPECT_TRUE(hflag);
        EXPECT_TRUE(sflag);
        EXPECT_TRUE(rflag);
        EXPECT_TRUE(wflag);
        EXPECT_EQ_INT(part, 2);
        EXPECT_EQ_INT(offset, 64);
        EXPECT_EQ_DOUBLE(scale, 2.0);
        EXPECT_NOTNULL(out);
        EXPECT_EQ_STR(out, "readelf.out");

        EXPECT_NOTNULL(sections);
        EXPECT_EQ_UINT(argparse_getlistsz(sections), 2);
        {
            char **items = argparse_getlist(sections);
            EXPECT_EQ_STR(items[0], ".text");
            EXPECT_EQ_STR(items[1], ".data");
        }

        EXPECT_EQ_UINT(argparse_getremargc(&ctx), (unsigned)expc);
        char **remv = argparse_getremargv(&ctx);
        EXPECT_NOTNULL(remv);
        for (size_t i = 0; i < (size_t)expc; i++)
            EXPECT_EQ_STR(remv[i], exprem[i]);

        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        bool hflag = false;
        bool sflag = false;
        bool rflag = false;
        bool wflag = false;
        int part = -1;
        long offset = -1;
        double scale = 0.0;
        char *out = NULL;
        struct argparse_list *sections = NULL;

        struct argparse_opt opts[] = {
            OPT_BOOL('h', "header", "", &hflag),
            OPT_BOOL('S', "sections", "", &sflag),
            OPT_BOOL('r', "relocations", "", &rflag),
            OPT_BOOL('W', "wide", "", &wflag),
            OPT_INT('p', "part", "", &part, OPT_REQUIRED),
            OPT_LONG('o', "offset", "", &offset, OPT_REQUIRED),
            OPT_DOUBLE('s', "scale", "", &scale, OPT_REQUIRED),
            OPT_STR('O', "output", "", &out, OPT_REQUIRED),
            OPT_LIST('e', "section", "", &sections),
            OPT_END(),
        };

        char *argv[200];
        const char *exprem[200];
        int argc = 0;
        int expc = 0;
        int target = 100;

        argv[argc++] = "-hSrwW";
        argv[argc++] = "-p";
        argv[argc++] = "1";
        argv[argc++] = "--offset";
        argv[argc++] = "128";
        argv[argc++] = "--scale=1.25";
        argv[argc++] = "-O";
        argv[argc++] = "readelf.out2";
        argv[argc++] = "--section=.init";
        argv[argc++] = "--section=.plt";
        argv[argc++] = "--section";
        argv[argc++] = ".fini";
        argv[argc++] = "--unknown-readelf2";

        argv[argc++] = "prog.elf";
        exprem[expc++] = argv[argc - 1];

        argv[argc++] = "--";
        argv[argc++] = "--fake-readelf2";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "-W";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "-p";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "4";
        exprem[expc++] = argv[argc - 1];
        argv[argc++] = "-";
        exprem[expc++] = argv[argc - 1];

        while (argc < target) {
            argv[argc++] = "pos2.elf";
            exprem[expc++] = argv[argc - 1];
        }

        EXPECT_EQ_INT(argc, target);
        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        argparse_setflags(&ctx, ARG_IGNORE);
        EXPECT_EQ_INT(argparse_parse(&ctx, argc, argv), 0);
        EXPECT_TRUE(hflag);
        EXPECT_TRUE(sflag);
        EXPECT_TRUE(rflag);
        EXPECT_TRUE(wflag);
        EXPECT_EQ_INT(part, 1);
        EXPECT_EQ_INT(offset, 128);
        EXPECT_EQ_DOUBLE(scale, 1.25);
        EXPECT_NOTNULL(out);
        EXPECT_EQ_STR(out, "readelf.out2");

        EXPECT_NOTNULL(sections);
        EXPECT_EQ_UINT(argparse_getlistsz(sections), 3);
        {
            char **items = argparse_getlist(sections);
            EXPECT_EQ_STR(items[0], ".init");
            EXPECT_EQ_STR(items[1], ".plt");
            EXPECT_EQ_STR(items[2], ".fini");
        }

        EXPECT_EQ_UINT(argparse_getremargc(&ctx), (unsigned)expc);
        char **remv = argparse_getremargv(&ctx);
        EXPECT_NOTNULL(remv);
        for (size_t i = 0; i < (size_t)expc; i++)
            EXPECT_EQ_STR(remv[i], exprem[i]);

        EXPECT_EQ_STR(argparse_strerror(&ctx), "");
        argparse_fini(&ctx);
    }
}

/* Render the help of ctx into buf through a temporary file. */
static void render_help(struct argparse *ctx, char *buf, size_t sz)
{
    FILE *f = tmpfile();
    size_t n = 0;

    buf[0] = '\0';
    if (f == NULL)
        return;
    argparse_help(ctx, f);
    rewind(f);
    n = fread(buf, 1, sz - 1, f);
    buf[n] = '\0';
    fclose(f);
}

/* Return the length of the longest line in text. */
static size_t max_line(const char *text)
{
    size_t max = 0, cur = 0;

    for (; *text; text++) {
        cur = *text == '\n' ? 0 : cur + 1;
        if (cur > max)
            max = cur;
    }

    return max;
}

UTEST_CASE(robust)
{
    {
        struct argparse ctx;
        struct argparse_opt opts[] = {OPT_END()};
        char longopt[1024];
        char *argv[] = {longopt};

        /* a long option name larger than any internal buffer */
        memset(longopt, 'x', sizeof(longopt) - 1);
        longopt[sizeof(longopt) - 1] = '\0';
        longopt[0] = longopt[1] = '-';
        longopt[600] = '=';

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv), -1);
        EXPECT_EQ_UINT(strlen(argparse_strerror(&ctx)), ARGPARSE_ERRSZ - 1);
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        bool v = false;
        struct argparse_opt opts[] = {
            OPT_BOOL('v', "verbose", "", &v),
            OPT_END(),
        };
        char *argv[] = {"-v", "-", "x"};
        char *argv2[] = {"--verbose=1"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 3, argv), 0);
        EXPECT_TRUE(v);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 2);
        EXPECT_EQ_STR(argparse_getremargv(&ctx)[0], "-");
        argparse_fini(&ctx);

        v = false;
        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, argv2), -1);
        EXPECT_FALSE(v);
        EXPECT_EQ_STR(argparse_strerror(&ctx),
                      "option takes no value: '--verbose'");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_list *inc = NULL, *lib = NULL;
        struct argparse_opt opts[] = {
            OPT_LIST('I', "include", "", &inc),
            OPT_LIST('L', "lib", "", &lib),
            OPT_END(),
        };
        char *argv[] = {"-Ia", "--lib", "x", "-I", "b", "--lib=y"};
        char *argv2[] = {"--include=", "c"};

        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 6, argv), 0);
        EXPECT_EQ_UINT(argparse_getlistsz(inc), 2);
        EXPECT_EQ_STR(argparse_getlist(inc)[1], "b");
        EXPECT_EQ_UINT(argparse_getlistsz(lib), 2);
        EXPECT_EQ_STR(argparse_getlist(lib)[1], "y");
        argparse_fini(&ctx);

        /* fini clears the context, a second call is harmless */
        argparse_fini(&ctx);
        EXPECT_NULL(ctx.lists);
        EXPECT_NULL(argparse_getremargv(&ctx));

        inc = NULL;
        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 2, argv2), -1);
        EXPECT_NULL(inc);
        EXPECT_EQ_STR(argparse_strerror(&ctx),
                      "missing value for option: '--include'");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        struct argparse_opt opts[] = {OPT_END()};
        char *argv[] = {"a"};

        EXPECT_EQ_INT(argparse_init(NULL, opts, NULL), -1);
        EXPECT_EQ_INT(argparse_init(&ctx, NULL, NULL), -1);
        EXPECT_EQ_INT(argparse_parse(NULL, 1, argv), -1);
        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 0, argv), 0);
        EXPECT_EQ_INT(argparse_parse(&ctx, 1, NULL), 0);
        EXPECT_EQ_UINT(argparse_getremargc(&ctx), 0);
        argparse_fini(&ctx);
        argparse_fini(NULL);
    }
}

UTEST_CASE(help)
{
    static char buf[4096];

    {
        struct argparse ctx;
        int n = 0;
        struct argparse_opt opts[] = {
            OPT_HELP(),
            OPT_GROUP("Build"),
            OPT_INT('j', "jobs", "number of jobs", &n, OPT_OPTIONAL),
            OPT_GROUP_END(),
            OPT_END(),
        };

        /* options are printed even without a description */
        EXPECT_EQ_INT(argparse_init(&ctx, opts, NULL), 0);
        render_help(&ctx, buf, sizeof(buf));
        EXPECT_EQ_STR(buf, "OPTIONS:\n\n"
                           "  -h, --help          show this help message\n"
                           "Build:\n"
                           "  -j, --jobs=<value>  number of jobs\n"
                           "\n");
        argparse_fini(&ctx);
    }

    {
        struct argparse ctx;
        bool v = false;
        struct argparse_opt opts[] = {
            OPT_BOOL('v', "verbose",
                     "a very long help text that has to be wrapped over "
                     "several lines because it does not fit into the eighty "
                     "columns of a terminal",
                     &v),
            OPT_END(),
        };
        struct argparse_desc desc = {
            .prog = "prog",
            .desc = "An overview that is long enough to need wrapping at the "
                    "terminal width, with the label on its first line.",
            .epilog = "See the documentation.",
        };

        EXPECT_EQ_INT(argparse_init(&ctx, opts, &desc), 0);
        render_help(&ctx, buf, sizeof(buf));
        EXPECT_EQ_STR(strstr(buf, "OVERVIEW: An overview"), buf);
        EXPECT_NOTNULL(strstr(buf, "\nUSAGE: prog [options]\n"));
        EXPECT_NOTNULL(strstr(buf, "\n                 because it"));
        EXPECT_NOTNULL(strstr(buf, "\n\nSee the documentation.\n"));
        EXPECT_LE_UINT(max_line(buf), 80);
        argparse_fini(&ctx);
    }
}

UTEST_SUITE(argparse)
{
    /* basic tests */
    UTEST_RUNCASE(bool);
    UTEST_RUNCASE(int);
    UTEST_RUNCASE(long);
    UTEST_RUNCASE(string);
    UTEST_RUNCASE(double);
    UTEST_RUNCASE(list);
    UTEST_RUNCASE(edge);
    UTEST_RUNCASE(robust);
    UTEST_RUNCASE(help);

    /* integration tests */
    UTEST_RUNCASE(gcc);
    UTEST_RUNCASE(as);
    UTEST_RUNCASE(ld);
    UTEST_RUNCASE(readelf);
}

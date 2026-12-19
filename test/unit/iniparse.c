

#include <iniparse.h>
#include <utest.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

UTEST_CASE(simple)
{
    struct iniFILE *fp = iniparse_open("data/simple.ini");
    EXPECT_NOTNULL(fp);
    EXPECT_EQ_INT(iniparse_parse(fp), 0);

    EXPECT_NOTNULL(iniparse_get(fp, "core", "repositoryFormat"));
    EXPECT_EQ_STR(iniparse_get(fp, "core", "repositoryFormat"), "0");
    EXPECT_EQ_STR(iniparse_get(fp, "core", "fileMode"), "true");
    EXPECT_EQ_STR(iniparse_get(fp, "core", "bare"), "false");
    EXPECT_EQ_STR(iniparse_get(fp, "core", "global"), "true");
    EXPECT_EQ_STR(iniparse_get(fp, "core", "ignoreCase"), "true");
    EXPECT_EQ_STR(iniparse_get(fp, "core", "unicode"), "true");

    EXPECT_NOTNULL(iniparse_get(fp, "remote \"origin\"", "url"));
    EXPECT_EQ_STR(iniparse_get(fp, "remote \"origin\"", "url"),
                  "git@github.com");
    EXPECT_EQ_STR(iniparse_get(fp, "remote \"origin\"", "fetch"),
                  "refs/heads/");

    EXPECT_EQ_STR(iniparse_get(fp, "branch \"main\"", "remote"), "origin");
    EXPECT_EQ_STR(iniparse_get(fp, "branch \"main\"", "merge"),
                  "refs/heads/main");
    EXPECT_EQ_STR(iniparse_get(fp, "branch \"main\"", "vscode-merge-base"),
                  "origin/main");

    EXPECT_NULL(iniparse_get(fp, "core", "nonexistent"));
    EXPECT_NULL(iniparse_get(fp, "nosuchsection", "key"));

    iniparse_close(fp);
}

UTEST_CASE(complex)
{
    struct iniFILE *fp = iniparse_open("data/complex.ini");
    EXPECT_NOTNULL(fp);
    EXPECT_EQ_INT(iniparse_parse(fp), 0);

    EXPECT_EQ_STR(iniparse_get(fp, "core", "editor"), "vim");
    EXPECT_EQ_STR(iniparse_get(fp, "core", "excludesfile"), "~/.gitignore");
    EXPECT_EQ_STR(iniparse_get(fp, "core", "autocrlf"), "input");
    EXPECT_EQ_STR(iniparse_get(fp, "core", "safecrlf"), "warn");
    EXPECT_EQ_STR(iniparse_get(fp, "core", "quotepath"), "false");
    EXPECT_EQ_STR(iniparse_get(fp, "core", "ignorecase"), "true");
    EXPECT_EQ_STR(iniparse_get(fp, "core", "longpaths"), "true");

    EXPECT_EQ_STR(iniparse_get(fp, "init", "defaultBranch"), "main");
    EXPECT_EQ_STR(iniparse_get(fp, "init", "templateDir"),
                  "/usr/share/git-core/templates");

    EXPECT_EQ_STR(iniparse_get(fp, "alias", "st"), "status");
    EXPECT_EQ_STR(iniparse_get(fp, "alias", "co"), "checkout");
    EXPECT_EQ_STR(iniparse_get(fp, "alias", "br"), "branch");
    EXPECT_EQ_STR(iniparse_get(fp, "alias", "ci"), "commit");
    EXPECT_EQ_STR(iniparse_get(fp, "alias", "unstage"), "reset HEAD --");
    EXPECT_EQ_STR(iniparse_get(fp, "alias", "last"), "log -1 HEAD");
    EXPECT_EQ_STR(iniparse_get(fp, "alias", "visual"), "!gitk");

    EXPECT_EQ_STR(iniparse_get(fp, "color", "ui"), "auto");
    EXPECT_EQ_STR(iniparse_get(fp, "color", "diff"), "auto");
    EXPECT_EQ_STR(iniparse_get(fp, "color", "status"), "auto");
    EXPECT_EQ_STR(iniparse_get(fp, "color", "branch"), "auto");
    EXPECT_EQ_STR(iniparse_get(fp, "color", "interactive"), "auto");
    EXPECT_EQ_STR(iniparse_get(fp, "color", "help"), "auto");
    EXPECT_EQ_STR(iniparse_get(fp, "color", "pager"), "true");

    EXPECT_EQ_STR(iniparse_get(fp, "color \"diff\"", "meta"), "yellow bold");
    EXPECT_EQ_STR(iniparse_get(fp, "color \"diff\"", "frag"), "magenta bold");
    EXPECT_EQ_STR(iniparse_get(fp, "color \"diff\"", "old"), "red bold");
    EXPECT_EQ_STR(iniparse_get(fp, "color \"diff\"", "new"), "green bold");
    EXPECT_EQ_STR(iniparse_get(fp, "color \"diff\"", "whitespace"),
                  "red reverse");

    EXPECT_EQ_STR(iniparse_get(fp, "push", "default"), "simple");
    EXPECT_EQ_STR(iniparse_get(fp, "push", "followTags"), "true");
    EXPECT_EQ_STR(iniparse_get(fp, "push", "matching"), "true");

    EXPECT_EQ_STR(iniparse_get(fp, "remote \"origin\"", "url"),
                  "git@github.com:username/repo.git");
    EXPECT_EQ_STR(iniparse_get(fp, "remote \"origin\"", "fetch"),
                  "+refs/heads/*:refs/remotes/origin/*");
    EXPECT_EQ_STR(iniparse_get(fp, "remote \"origin\"", "pushurl"),
                  "git@github.com:username/repo.git");
    EXPECT_EQ_STR(iniparse_get(fp, "remote \"origin\"", "push"),
                  "refs/heads/main:refs/heads/main");

    EXPECT_EQ_STR(iniparse_get(fp, "branch \"main\"", "remote"), "origin");
    EXPECT_EQ_STR(iniparse_get(fp, "branch \"main\"", "merge"),
                  "refs/heads/main");
    EXPECT_EQ_STR(iniparse_get(fp, "branch \"main\"", "rebase"), "true");
    EXPECT_EQ_STR(iniparse_get(fp, "branch \"main\"", "autostash"), "true");

    EXPECT_EQ_STR(iniparse_get(fp, "merge", "tool"), "vimdiff");
    EXPECT_EQ_STR(iniparse_get(fp, "merge", "conflictstyle"), "diff3");
    EXPECT_EQ_STR(iniparse_get(fp, "merge", "log"), "true");
    EXPECT_EQ_STR(iniparse_get(fp, "merge", "maxParents"), "2");

    EXPECT_EQ_STR(iniparse_get(fp, "merge \"custom-merge\"", "name"),
                  "Custom Merge Driver");
    EXPECT_EQ_STR(iniparse_get(fp, "merge \"custom-merge\"", "driver"),
                  "custom-merge-driver %O %A %B");
    EXPECT_EQ_STR(iniparse_get(fp, "merge \"custom-merge\"", "recursive"),
                  "binary");

    EXPECT_EQ_STR(iniparse_get(fp, "filter \"lfs\"", "clean"),
                  "git-lfs clean -- %f");
    EXPECT_EQ_STR(iniparse_get(fp, "filter \"lfs\"", "smudge"),
                  "git-lfs smudge -- %f");
    EXPECT_EQ_STR(iniparse_get(fp, "filter \"lfs\"", "process"),
                  "git-lfs filter-process");
    EXPECT_EQ_STR(iniparse_get(fp, "filter \"lfs\"", "required"), "true");

    EXPECT_NOTNULL(iniparse_get(fp, "credential", "helper"));
    EXPECT_EQ_STR(iniparse_get(fp, "credential", "store"), "true");

    EXPECT_NOTNULL(iniparse_get(fp, "include", "path"));

    EXPECT_EQ_STR(iniparse_get(fp, "user", "name"), "John Doe");
    EXPECT_EQ_STR(iniparse_get(fp, "user", "email"), "john.doe@example.com");
    EXPECT_EQ_STR(iniparse_get(fp, "user", "signingkey"), "ABCD1234");
    EXPECT_EQ_STR(iniparse_get(fp, "user", "sign"), "true");

    EXPECT_EQ_STR(iniparse_get(fp, "commit", "template"), "~/.gitmessage");
    EXPECT_EQ_STR(iniparse_get(fp, "commit", "gpgsign"), "true");
    EXPECT_EQ_STR(iniparse_get(fp, "commit", "cleanup"), "strip");
    EXPECT_EQ_STR(iniparse_get(fp, "commit", "verbose"), "true");

    EXPECT_EQ_STR(iniparse_get(fp, "status", "showStash"), "true");
    EXPECT_EQ_STR(iniparse_get(fp, "status", "showUntrackedFiles"), "all");
    EXPECT_EQ_STR(iniparse_get(fp, "status", "showIgnoredFiles"), "true");
    EXPECT_EQ_STR(iniparse_get(fp, "status", "submoduleSummary"), "true");

    EXPECT_EQ_STR(iniparse_get(fp, "url \"git@github.com:\"", "insteadOf"),
                  "https://github.com/");
    EXPECT_EQ_STR(iniparse_get(fp, "url \"git@github.com:\"", "pushInsteadOf"),
                  "git://github.com/");

    EXPECT_NULL(iniparse_get(fp, "core", "nonexistent"));
    EXPECT_NULL(iniparse_get(fp, "nosuchsection", "key"));

    iniparse_close(fp);
}

UTEST_CASE(edge)
{
    struct iniFILE *fp = iniparse_open("data/edge.ini");
    EXPECT_NOTNULL(fp);
    EXPECT_EQ_INT(iniparse_parse(fp), 0);

    EXPECT_EQ_STR(iniparse_get(fp, "space in value", "key"),
                  "value with spaces inside");
    EXPECT_EQ_STR(iniparse_get(fp, "space in value", "trimmed"),
                  "leading and trailing spaces");

    EXPECT_EQ_STR(iniparse_get(fp, "section", "inside"),
                  "section name has spaces in brackets");
    EXPECT_EQ_STR(iniparse_get(fp, "section", "no_space"),
                  "same section name without spaces in brackets");

    EXPECT_NOTNULL(iniparse_get(fp, "empty", "empty_value"));
    EXPECT_EQ_STR(iniparse_get(fp, "empty", "empty_value"), "");

    EXPECT_EQ_STR(iniparse_get(fp, "extra", "pair"), "key=value");
    EXPECT_EQ_STR(iniparse_get(fp, "extra", "with_hash"), "value#not_comment");
    EXPECT_EQ_STR(iniparse_get(fp, "extra", "semicolon"), "value;not_comment");

    EXPECT_NULL(iniparse_get(fp, "only_section", "any"));
    EXPECT_NULL(iniparse_get(fp, "last_section_no_entry", "any"));

    EXPECT_EQ_STR(iniparse_get(fp, "blank_lines", "first"), "one");
    EXPECT_EQ_STR(iniparse_get(fp, "blank_lines", "second"), "two");
    EXPECT_EQ_STR(iniparse_get(fp, "blank_lines", "third"), "three");

    EXPECT_EQ_STR(iniparse_get(fp, "comments", "real"), "value");
    EXPECT_EQ_STR(iniparse_get(fp, "comments", "another"), "here");

    EXPECT_EQ_STR(iniparse_get(fp, "tab_key", "indented"), "tab before key");

    EXPECT_EQ_STR(iniparse_get(fp, "subsection", "with_quotes"),
                  "section \"has\" quotes");

    EXPECT_EQ_STR(iniparse_get(fp, "spaces_after_value", "trailing"), "value");
    EXPECT_EQ_STR(iniparse_get(fp, "spaces_after_value", "many_trailing"), "x");
    EXPECT_EQ_STR(iniparse_get(fp, "spaces_after_value", "mixed"), "value");

    EXPECT_EQ_STR(iniparse_get(fp, "spaces_around_equals", "loose"), "val");
    EXPECT_EQ_STR(iniparse_get(fp, "spaces_around_equals", "wide"), "val");
    EXPECT_EQ_STR(iniparse_get(fp, "spaces_around_equals", "tab_after_val"),
                  "v");

    EXPECT_EQ_STR(iniparse_get(fp, "leading_spaces_value", "normal"), "value");
    EXPECT_EQ_STR(iniparse_get(fp, "leading_spaces_value", "spaced"), "value");

    EXPECT_NOTNULL(iniparse_get(fp, "whitespace_only_value", "key"));
    EXPECT_EQ_STR(iniparse_get(fp, "whitespace_only_value", "key"), "");
    EXPECT_NOTNULL(iniparse_get(fp, "whitespace_only_value", "key2"));
    EXPECT_EQ_STR(iniparse_get(fp, "whitespace_only_value", "key2"), "");

    EXPECT_NULL(iniparse_get(fp, "nonexistent_section", "key"));
    EXPECT_NULL(iniparse_get(fp, "section", "nonexistent_key"));

    EXPECT_NULL(iniparse_get(fp, "NoSuchSection", "key"));
    EXPECT_NULL(iniparse_get(fp, "space in value", "nonexistent_key"));
    EXPECT_NULL(iniparse_get(fp, "extra", "missing"));
    EXPECT_NULL(iniparse_get(fp, "blank_lines", "fourth"));
    EXPECT_NULL(iniparse_get(fp, "comments", "absent"));
    EXPECT_NULL(iniparse_get(fp, "tab_key", "other"));
    EXPECT_NULL(iniparse_get(fp, "subsection", "other_key"));
    EXPECT_NULL(iniparse_get(fp, "spaces_after_value", "absent"));
    EXPECT_NULL(iniparse_get(fp, "spaces_around_equals", "missing"));
    EXPECT_NULL(iniparse_get(fp, "leading_spaces_value", "other"));
    EXPECT_NULL(iniparse_get(fp, "whitespace_only_value", "key3"));

    EXPECT_NULL(iniparse_get(fp, "", "key"));
    EXPECT_NULL(iniparse_get(fp, "section", ""));
    EXPECT_NULL(iniparse_get(fp, "wrong_section", "inside"));
    EXPECT_NULL(iniparse_get(fp, "section ", "no_space"));
    EXPECT_NULL(iniparse_get(fp, " section", "inside"));

    iniparse_close(fp);
}

UTEST_CASE(modify)
{
    struct iniFILE *fp = iniparse_open("data/simple.ini");
    EXPECT_NOTNULL(fp);
    EXPECT_EQ_INT(iniparse_parse(fp), 0);

    EXPECT_EQ_INT(iniparse_set(fp, "core", "bare", "true"), 0);
    EXPECT_EQ_STR(iniparse_get(fp, "core", "bare"), "true");

    EXPECT_EQ_INT(iniparse_set(fp, "core", "newkey", "newval"), 0);
    EXPECT_EQ_STR(iniparse_get(fp, "core", "newkey"), "newval");

    EXPECT_EQ_INT(iniparse_set(fp, "newsection", "alpha", "beta"), 0);
    EXPECT_EQ_STR(iniparse_get(fp, "newsection", "alpha"), "beta");

    EXPECT_EQ_INT(iniparse_set(fp, "core", "nullval", NULL), 0);
    EXPECT_NULL(iniparse_get(fp, "core", "nullval"));

    EXPECT_EQ_INT(iniparse_set(fp, "core", "nullval", "restored"), 0);
    EXPECT_EQ_STR(iniparse_get(fp, "core", "nullval"), "restored");

    EXPECT_EQ_INT(iniparse_unset(fp, "core", "bare"), 0);
    EXPECT_NULL(iniparse_get(fp, "core", "bare"));

    EXPECT_EQ_INT(iniparse_unset(fp, "core", "nonexistent"), -1);
    EXPECT_EQ_INT(iniparse_unset(fp, "nosuchsection", "key"), -1);

    EXPECT_EQ_INT(iniparse_set(fp, "core", "bare", "false"), 0);
    EXPECT_EQ_STR(iniparse_get(fp, "core", "bare"), "false");

    EXPECT_EQ_INT(iniparse_unset(fp, "core", "newkey"), 0);
    EXPECT_NULL(iniparse_get(fp, "core", "newkey"));
    EXPECT_EQ_INT(iniparse_unset(fp, "core", "newkey"), -1);

    iniparse_close(fp);
}

UTEST_CASE(create)
{
    EXPECT_NULL(iniparse_create(NULL));

    struct iniFILE *fp = iniparse_create("data/tmp_create.ini");
    EXPECT_NOTNULL(fp);

    EXPECT_EQ_INT(iniparse_parse(fp), 0);

    EXPECT_NULL(iniparse_get(fp, "core", "bare"));

    EXPECT_EQ_INT(iniparse_set(fp, "core", "bare", "false"), 0);
    EXPECT_EQ_INT(iniparse_set(fp, "core", "fileMode", "true"), 0);
    EXPECT_EQ_INT(iniparse_set(fp, "core", "repositoryFormat", "0"), 0);
    EXPECT_EQ_INT(
        iniparse_set(fp, "remote \"origin\"", "url", "git@github.com"), 0);
    EXPECT_EQ_INT(
        iniparse_set(fp, "remote \"origin\"", "fetch", "refs/heads/*"), 0);

    EXPECT_EQ_STR(iniparse_get(fp, "core", "bare"), "false");
    EXPECT_EQ_STR(iniparse_get(fp, "core", "fileMode"), "true");
    EXPECT_EQ_STR(iniparse_get(fp, "remote \"origin\"", "url"),
                  "git@github.com");

    EXPECT_GT_INT(iniparse_write(fp), 0);
    iniparse_close(fp);

    struct iniFILE *fp2 = iniparse_open("data/tmp_create.ini");
    EXPECT_NOTNULL(fp2);
    EXPECT_EQ_INT(iniparse_parse(fp2), 0);
    EXPECT_EQ_STR(iniparse_get(fp2, "core", "bare"), "false");
    EXPECT_EQ_STR(iniparse_get(fp2, "core", "fileMode"), "true");
    EXPECT_EQ_STR(iniparse_get(fp2, "core", "repositoryFormat"), "0");
    EXPECT_EQ_STR(iniparse_get(fp2, "remote \"origin\"", "url"),
                  "git@github.com");
    EXPECT_EQ_STR(iniparse_get(fp2, "remote \"origin\"", "fetch"),
                  "refs/heads/*");
    EXPECT_NULL(iniparse_get(fp2, "core", "nonexistent"));
    iniparse_close(fp2);

    remove("data/tmp_create.ini");
}

UTEST_CASE(persist)
{
    struct iniFILE *fp = iniparse_open("data/simple.ini");
    EXPECT_NOTNULL(fp);
    EXPECT_EQ_INT(iniparse_parse(fp), 0);

    EXPECT_EQ_INT(iniparse_set(fp, "core", "bare", "true"), 0);
    EXPECT_EQ_INT(iniparse_set(fp, "core", "added", "yes"), 0);
    EXPECT_EQ_INT(iniparse_unset(fp, "core", "fileMode"), 0);
    EXPECT_EQ_INT(iniparse_set(fp, "new", "key", "val"), 0);

    EXPECT_GT_INT(iniparse_writeto(fp, "data/tmp_persist.ini"), 0);
    iniparse_close(fp);

    struct iniFILE *fp2 = iniparse_open("data/tmp_persist.ini");
    EXPECT_NOTNULL(fp2);
    EXPECT_EQ_INT(iniparse_parse(fp2), 0);

    EXPECT_EQ_STR(iniparse_get(fp2, "core", "bare"), "true");
    EXPECT_EQ_STR(iniparse_get(fp2, "core", "added"), "yes");
    EXPECT_NULL(iniparse_get(fp2, "core", "fileMode"));
    EXPECT_EQ_STR(iniparse_get(fp2, "new", "key"), "val");
    EXPECT_EQ_STR(iniparse_get(fp2, "core", "repositoryFormat"), "0");
    EXPECT_EQ_STR(iniparse_get(fp2, "remote \"origin\"", "url"),
                  "git@github.com");
    iniparse_close(fp2);

    remove("data/tmp_persist.ini");
}

UTEST_CASE(dump)
{
    struct iniFILE *fp = iniparse_open("data/simple.ini");
    EXPECT_NOTNULL(fp);
    EXPECT_EQ_INT(iniparse_parse(fp), 0);

    FILE *f = fopen("data/tmp_dump.ini", "w");
    EXPECT_NOTNULL(f);
    EXPECT_GT_INT(iniparse_fprint(fp, f), 0);
    fclose(f);
    remove("data/tmp_dump.ini");

    char buf[4096];
    int n = iniparse_snprint(fp, buf, sizeof(buf));
    EXPECT_GT_INT(n, 0);
    EXPECT_NOTNULL(strstr(buf, "core.repositoryFormat=0"));
    EXPECT_NOTNULL(strstr(buf, "core.bare=false"));
    EXPECT_NOTNULL(strstr(buf, "remote \"origin\".url=git@github.com"));

    char small[8];
    int n2 = iniparse_snprint(fp, small, sizeof(small));
    EXPECT_GT_INT(n2, 0);
    EXPECT_GT_INT(n2, (int)sizeof(small));

    char spbuf[4096];
    int n3 = iniparse_sprint(fp, spbuf);
    EXPECT_GT_INT(n3, 0);
    EXPECT_EQ_INT(n3, n);

    iniparse_close(fp);
}

/* Write content to path and parse it, NULL on any failure. */
static struct iniFILE *load_str(const char *path, const char *content,
                                size_t len)
{
    FILE *f = fopen(path, "wb");

    if (f == NULL)
        return NULL;
    fwrite(content, 1, len, f);
    fclose(f);

    return iniparse_load(path);
}

#define LOAD(path, str) load_str(path, str, sizeof(str) - 1)

UTEST_CASE(open_errors)
{
    EXPECT_NULL(iniparse_open(NULL));
    EXPECT_NULL(iniparse_open("data/no_such_file.ini"));
    EXPECT_NULL(iniparse_load("data/no_such_file.ini"));
    EXPECT_EQ_INT(iniparse_parse(NULL), -1);
    iniparse_close(NULL);

    EXPECT_NULL(iniparse_get(NULL, "a", "b"));
    EXPECT_EQ_INT(iniparse_has(NULL, "a", "b"), 0);
    EXPECT_EQ_INT(iniparse_set(NULL, "a", "b", "c"), -1);
    EXPECT_EQ_INT(iniparse_unset(NULL, "a", "b"), -1);
    EXPECT_EQ_INT(iniparse_write(NULL), -1);
    EXPECT_EQ_INT(iniparse_fprint(NULL, stdout), -1);
    EXPECT_EQ_INT(iniparse_snprint(NULL, NULL, 0), -1);

    struct iniFILE *fp = iniparse_create("data/tmp_unused.ini");
    EXPECT_NOTNULL(fp);
    EXPECT_NULL(iniparse_get(fp, NULL, "b"));
    EXPECT_NULL(iniparse_get(fp, "a", NULL));
    EXPECT_EQ_INT(iniparse_set(fp, NULL, "b", "c"), -1);
    EXPECT_EQ_INT(iniparse_set(fp, "a", NULL, "c"), -1);
    EXPECT_EQ_INT(iniparse_unset(fp, NULL, "b"), -1);
    EXPECT_EQ_INT(iniparse_writeto(fp, NULL), -1);
    iniparse_close(fp);
}

UTEST_CASE(empty)
{
    struct iniFILE *fp = LOAD("data/tmp_empty.ini", "");

    EXPECT_NOTNULL(fp);
    EXPECT_NULL(iniparse_get(fp, "", "key"));
    EXPECT_EQ_INT(iniparse_snprint(fp, NULL, 0), 0);
    iniparse_close(fp);

    fp = LOAD("data/tmp_empty.ini", "\n\n  ; only comments\n# here\n");
    EXPECT_NOTNULL(fp);
    EXPECT_EQ_INT(iniparse_snprint(fp, NULL, 0), 0);
    iniparse_close(fp);

    remove("data/tmp_empty.ini");
}

UTEST_CASE(no_newline)
{
    struct iniFILE *fp = LOAD("data/tmp_nonl.ini", "[a]\nx = 1\nflag");

    EXPECT_NOTNULL(fp);
    EXPECT_EQ_STR(iniparse_get(fp, "a", "x"), "1");
    EXPECT_EQ_INT(iniparse_has(fp, "a", "flag"), 1);
    EXPECT_NULL(iniparse_get(fp, "a", "flag"));
    EXPECT_EQ_INT(iniparse_has(fp, "a", "nope"), 0);
    iniparse_close(fp);

    fp = LOAD("data/tmp_nonl.ini", "[a]\nx = last");
    EXPECT_NOTNULL(fp);
    EXPECT_EQ_STR(iniparse_get(fp, "a", "x"), "last");
    iniparse_close(fp);

    remove("data/tmp_nonl.ini");
}

UTEST_CASE(page_size)
{
    const size_t sizes[] = {4096, 16384, 65536};

    for (size_t i = 0; i < sizeof(sizes) / sizeof(sizes[0]); i++) {
        size_t sz = sizes[i];
        char *buf = malloc(sz);
        struct iniFILE *fp;

        EXPECT_NOTNULL(buf);
        /* "[a]\nk = vvvv...v" filling exactly sz bytes, no newline */
        memset(buf, 'v', sz);
        memcpy(buf, "[a]\nk = ", 8);
        fp = load_str("data/tmp_page.ini", buf, sz);
        EXPECT_NOTNULL(fp);
        EXPECT_EQ_UINT(strlen(iniparse_get(fp, "a", "k")), sz - 8);
        iniparse_close(fp);
        free(buf);
    }

    remove("data/tmp_page.ini");
}

UTEST_CASE(syntax)
{
    struct iniFILE *fp =
        LOAD("data/tmp_syntax.ini", "\xEF\xBB\xBFtop = 1\r\n"
                                    "[a] ; trailing comment\r\n"
                                    "k = v\r\n"
                                    "k = again\r\n"
                                    "[]\r\n"
                                    "second = 2\r\n"
                                    "[a]\r\n"
                                    "j = 3\r\n");

    EXPECT_NOTNULL(fp);
    EXPECT_EQ_STR(iniparse_get(fp, "", "top"), "1");
    EXPECT_EQ_STR(iniparse_get(fp, "", "second"), "2");
    EXPECT_EQ_STR(iniparse_get(fp, "a", "k"), "again");
    EXPECT_EQ_STR(iniparse_get(fp, "a", "j"), "3");
    EXPECT_EQ_UINT(fp->nsecs, 2);

    /* parsing again is a no-op */
    EXPECT_EQ_INT(iniparse_parse(fp), 0);
    EXPECT_EQ_STR(iniparse_get(fp, "a", "k"), "again");
    iniparse_close(fp);

    EXPECT_NULL(LOAD("data/tmp_syntax.ini", "[a]\nk = v\n[broken\nx = 1\n"));

    remove("data/tmp_syntax.ini");
}

UTEST_CASE(set_alias)
{
    struct iniFILE *fp = iniparse_create("data/tmp_alias.ini");

    EXPECT_NOTNULL(fp);
    EXPECT_EQ_INT(iniparse_set(fp, "a", "k", "value"), 0);
    EXPECT_EQ_INT(iniparse_set(fp, "a", "k", iniparse_get(fp, "a", "k")), 0);
    EXPECT_EQ_STR(iniparse_get(fp, "a", "k"), "value");

    EXPECT_EQ_INT(iniparse_set(fp, "a", "j", "other"), 0);
    EXPECT_EQ_INT(iniparse_unset(fp, "a", "k"), 0);
    EXPECT_EQ_STR(iniparse_get(fp, "a", "j"), "other");
    EXPECT_EQ_INT(iniparse_set(fp, "a", "k", "back"), 0);
    EXPECT_EQ_STR(iniparse_get(fp, "a", "k"), "back");
    EXPECT_EQ_UINT(fp->secs[0].nentries, 2);
    iniparse_close(fp);
}

UTEST_CASE(roundtrip)
{
    struct iniFILE *fp = iniparse_create("data/tmp_roundtrip.ini");

    EXPECT_NOTNULL(fp);
    EXPECT_EQ_INT(iniparse_set(fp, "s", "k", "v"), 0);
    EXPECT_EQ_INT(iniparse_set(fp, "", "global", "g"), 0);
    EXPECT_EQ_INT(iniparse_set(fp, "s", "flag", NULL), 0);
    EXPECT_EQ_INT(iniparse_set(fp, "s", "empty", ""), 0);
    EXPECT_GT_INT(iniparse_write(fp), 0);
    iniparse_close(fp);

    fp = iniparse_load("data/tmp_roundtrip.ini");
    EXPECT_NOTNULL(fp);
    EXPECT_EQ_STR(iniparse_get(fp, "", "global"), "g");
    EXPECT_EQ_STR(iniparse_get(fp, "s", "k"), "v");
    EXPECT_EQ_INT(iniparse_has(fp, "s", "flag"), 1);
    EXPECT_NULL(iniparse_get(fp, "s", "flag"));
    EXPECT_EQ_STR(iniparse_get(fp, "s", "empty"), "");
    iniparse_close(fp);

    remove("data/tmp_roundtrip.ini");
}

UTEST_CASE(write_errors)
{
    struct iniFILE *fp = iniparse_create("data/no_such_dir/x.ini");
    FILE *f;

    EXPECT_NOTNULL(fp);
    EXPECT_EQ_INT(iniparse_set(fp, "a", "k", "v"), 0);
    EXPECT_EQ_INT(iniparse_write(fp), -1);
    iniparse_close(fp);

    /* a failed rename leaves no lock file behind */
    fp = iniparse_create("data");
    EXPECT_NOTNULL(fp);
    EXPECT_EQ_INT(iniparse_set(fp, "a", "k", "v"), 0);
    EXPECT_EQ_INT(iniparse_write(fp), -1);
    f = fopen("data.lock", "r");
    EXPECT_NULL(f);
    if (f != NULL)
        fclose(f);
    iniparse_close(fp);
}

UTEST_CASE(print)
{
    struct iniFILE *fp = iniparse_create("data/tmp_unused.ini");
    char buf[64], small[8];
    int n;

    EXPECT_NOTNULL(fp);
    EXPECT_EQ_INT(iniparse_set(fp, "a", "k", "v"), 0);
    EXPECT_EQ_INT(iniparse_set(fp, "a", "j", "w"), 0);
    EXPECT_EQ_INT(iniparse_set(fp, "a", "gone", "x"), 0);
    EXPECT_EQ_INT(iniparse_unset(fp, "a", "gone"), 0);

    n = iniparse_snprint(fp, NULL, 0);
    EXPECT_EQ_INT(n, 12);
    EXPECT_EQ_INT(iniparse_snprint(fp, buf, sizeof(buf)), n);
    EXPECT_EQ_STR(buf, "a.k=v\na.j=w\n");

    EXPECT_EQ_INT(iniparse_snprint(fp, small, sizeof(small)), n);
    EXPECT_EQ_STR(small, "a.k=v\na");

    iniparse_close(fp);
}

UTEST_SUITE(iniparse)
{
    UTEST_RUNCASE(simple);
    UTEST_RUNCASE(complex);
    UTEST_RUNCASE(edge);
    UTEST_RUNCASE(modify);
    UTEST_RUNCASE(create);
    UTEST_RUNCASE(persist);
    UTEST_RUNCASE(dump);
    UTEST_RUNCASE(open_errors);
    UTEST_RUNCASE(empty);
    UTEST_RUNCASE(no_newline);
    UTEST_RUNCASE(page_size);
    UTEST_RUNCASE(syntax);
    UTEST_RUNCASE(set_alias);
    UTEST_RUNCASE(roundtrip);
    UTEST_RUNCASE(write_errors);
    UTEST_RUNCASE(print);
}

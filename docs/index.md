---
title: "Standalone C libraries: argument parser, INI parser, unit tests"
description: >-
  util is a set of small, standalone C libraries: argparse (GNU/POSIX
  command-line argument parser), iniparse (INI file reader and writer) and
  utest (multi-threaded unit testing). Each is one .h and one .c file.
keywords: C library, C argument parser, argparse C, getopt alternative, INI parser C, INI writer, C unit testing, unit test framework C, header and source
hide:
  - navigation
  - toc
---

<div class="hero" markdown>

# util

![util](assets/logo-light.png#only-light){ width="340" }
![util](assets/logo-dark.png#only-dark){ width="340" }

<p class="tagline">Small, standalone C libraries for argument parsing, INI files and unit testing. Each module is one header and one source file: copy the pair into your project and build.</p>

[Get started](getting-started.md){ .md-button .md-button--primary }
[View on GitHub](https://github.com/unsigend/util){ .md-button }

</div>

## Modules

<div class="grid cards" markdown>

-   :material-console-line: **[argparse](argparse.md)**

    ---

    Command-line argument parser with GNU/POSIX syntax: short and long options,
    `-abc` bundling, `--opt=value`, repeatable list options and generated `--help`.

-   :material-file-cog-outline: **[iniparse](iniparse.md)**

    ---

    INI file reader and writer with a `FILE`-like API: read, set, remove and
    atomically write back keys, or create new files from scratch.

-   :material-check-all: **[utest](utest.md)**

    ---

    Macro-based unit testing framework with suites, cases, typed assertions
    and parallel suite execution on a thread pool.

</div>

## Why util

- **Standalone.** No module depends on another. Each one is `include/<module>.h` plus `src/<module>.c`.
- **Small.** Every module is a few hundred lines of C11 that you can read in one sitting.
- **Tested.** The unit tests run with AddressSanitizer and UBSan on Linux and macOS.
- **C++ friendly.** The headers are wrapped in `extern "C"`.
- **MIT licensed.** Free for open source and commercial use.

## A taste

```c
#include <argparse.h>
#include <stdbool.h>
#include <stdio.h>

int main(int argc, char **argv)
{
    bool verbose = false;
    const char *output = "a.out";

    struct argparse_opt opts[] = {
        OPT_HELP(),
        OPT_BOOL('v', "verbose", "enable verbose output", &verbose),
        OPT_STR('o', "output", "output file", &output, OPT_REQUIRED),
        OPT_END(),
    };

    struct argparse ctx;
    argparse_init(&ctx, opts, NULL);
    if (argparse_parse(&ctx, argc - 1, argv + 1) == -1) {
        fprintf(stderr, "error: %s\n", argparse_strerror(&ctx));
        argparse_fini(&ctx);
        return 1;
    }

    printf("output=%s verbose=%d\n", output, verbose);
    argparse_fini(&ctx);
    return 0;
}
```

```console
$ cc -I include demo.c src/argparse.c -o demo && ./demo -v -o app
output=app verbose=1
```

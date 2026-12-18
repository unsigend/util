<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/assets/logo-dark.png">
    <img src="docs/assets/logo-light.png" alt="util" width="320">
  </picture>
</p>

<p align="center">
  Small, standalone C libraries for argument parsing, INI files and unit testing.
</p>

<p align="center">
  <a href="https://github.com/unsigend/util/actions/workflows/ci.yml"><img src="https://github.com/unsigend/util/actions/workflows/ci.yml/badge.svg" alt="CI"></a>
  <a href="https://github.com/unsigend/util/tags"><img src="https://img.shields.io/github/v/tag/unsigend/util?label=version&color=blue" alt="version"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/license-MIT-green" alt="MIT license"></a>
  <a href="https://unsigend.github.io/util"><img src="https://img.shields.io/badge/docs-online-be1d1d" alt="documentation"></a>
</p>

---

**util** is a set of small C11 libraries. None of them depends on another, and
each one is a single header plus a single source file: copy the pair into your
project, or build them all as `libutil`.

| Module | What it does |
| ------ | ------------ |
| [**argparse**](https://unsigend.github.io/util/argparse/) | Command-line argument parser with GNU/POSIX syntax: short and long options, `-abc` bundling, `--opt=value`, typed values, list options and generated `--help` |
| [**iniparse**](https://unsigend.github.io/util/iniparse/) | INI file reader and writer with a `FILE`-like API: get, set, unset and atomically write back keys |
| [**utest**](https://unsigend.github.io/util/utest/) | Macro-based unit testing framework with suites, typed assertions and parallel suite execution |

## Example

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

## Getting started

**Use one module:** copy `include/<module>.h` and `src/<module>.c` into your
project. utest also needs `-pthread`; iniparse needs `-D_POSIX_C_SOURCE=200809L`
on Linux.

**Build the library:**

```bash
git clone https://github.com/unsigend/util.git
cd util
make all     # build/<os>/lib/libutil.a and libutil.so / libutil.dylib
make test    # run the unit tests
make help    # list all targets
```

Requires a C11 compiler (GCC or Clang) on Linux or macOS. See the
[documentation](https://unsigend.github.io/util) for the full API of each module.

## Contributing

Bug reports, ideas and pull requests are welcome. Please open an issue first for
larger changes.

## License

[MIT](LICENSE), Copyright (c) 2025 - 2026 Yixiang Qiu

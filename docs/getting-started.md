---
title: Getting started
description: >-
  How to use util in a C project: copy a single module (one .h and one .c
  file), or build libutil as a static or shared library with make and link it.
---

# Getting started

There are two ways to use util. Copy just the modules you need into your own
project, or build the whole library and link it.

## Requirements

- A C11 compiler: GCC or Clang
- A POSIX system: Linux or macOS
- GNU Make, only to build the library or run the tests

## Use a single module

Every module is self-contained. Copy its header and source into your project
and compile them with your code:

| Module                  | Files                                    | Extra flags                            |
| ----------------------- | ---------------------------------------- | -------------------------------------- |
| [argparse](argparse.md) | `include/argparse.h`, `src/argparse.c`   | none                                   |
| [iniparse](iniparse.md) | `include/iniparse.h`, `src/iniparse.c`   | none                                   |
| [utest](utest.md)       | `include/utest.h`, `src/utest.c`         | `-pthread`                             |

```bash
cc -std=c11 -I include main.c src/argparse.c -o main
```

!!! tip
    Use this option if you only need one or two modules. There's no library to
    build or install, and the files can be vendored into your repository as they are.

## Build the library

```bash
git clone https://github.com/unsigend/util.git
cd util
make all
```

This builds `libutil.a` and `libutil.so` (or `libutil.dylib` on macOS) into
`build/<os>/lib/`, where `<os>` is `linux` or `darwin`. Link against it with
the headers in `include/`:

```bash
cc -I util/include main.c -L util/build/linux/lib -lutil -pthread -o main
```

### Configuration

Defaults live in `mk/config.mk`, and any of them can be overridden on the
command line:

| Variable   | Default             | Meaning                                                   |
| ---------- | ------------------- | --------------------------------------------------------- |
| `DEBUG`    | `1`                 | `1`: `-O0 -g3` with sanitizers; `0`: optimized with `-O2` |
| `SAN`      | `address,undefined` | Sanitizers used when `DEBUG=1`                            |
| `LIB_NAME` | `util`              | Name of the built library                                 |

```bash
make DEBUG=0 all
```

## Make targets

| Target                | Description                                           |
| --------------------- | ----------------------------------------------------- |
| `make all`            | Build the static and shared libraries                 |
| `make static`         | Build `libutil.a`                                     |
| `make shared`         | Build `libutil.so` / `libutil.dylib`                  |
| `make test`           | Build and run all unit tests                          |
| `make test-<module>`  | Run one module's tests, e.g. `make test-argparse`     |
| `make doc`            | Serve this documentation at `localhost:8000`          |
| `make doc-html`       | Build this documentation into `build/docs`            |
| `make docker`         | Open a shell in a Linux container with the repo mounted |
| `make clang`          | Generate `compile_commands.json`                      |
| `make format`         | Run `clang-format` over the sources                   |
| `make clean`          | Remove the build directory                            |
| `make version`        | Print the library version                             |
| `make help`           | List all targets                                      |

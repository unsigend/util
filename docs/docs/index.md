---
title: Introduction
description: Modern, lightweight C utility library
---

<p align="center">
  <img src="assets/logo.png" alt="util logo" width="300"/>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/license-MIT-green" />
  <img src="https://img.shields.io/badge/version-1.1.2-blue" />
  <img src="https://img.shields.io/badge/language-C-red" />
</p>

## Overview

Util is a modern, lightweight C utility library that extends the standard C library with a collection of independent, reusable modules. Each module can be used on its own with no external dependencies.

- **Modular Design**: Each module is independent and can be used separately
- **Cross-Platform**: Works Unix System like Linux, macOS.
- **C++ Compatible**: All modules are compatible with C++ code
- **MIT Licensed**: Free to use in both open-source and commercial projects
- **Zero Dependencies**: No external dependencies required
- **Modern C**: Written in modern C with clean, maintainable code

## Requirements

- GCC or Clang with C11 support
- GNU Make 3.81 or later
- glibc or compatible standard C library

## Quick Start

### 1. Clone

```bash
git clone https://github.com/unsigned/util.git
cd util
```

### 2. Configure

Edit `mk/config.mk`, or override on the command line (`make DEBUG=0 all`). The key options are:

- `LIB_NAME` — library name, default `util`
- `DEBUG` — `0` for release (`-O2`), `1` for debug with sanitizers
- `SAN` — sanitizers used when `DEBUG=1`, default `address,undefined`

### 3. Build

```bash
make all
```

Headers are in `include/`, the built libraries are in `build/<os>/lib/`.
Each module is also standalone: copying `include/<module>.h` and `src/<module>.c`
into your project is enough.

### 4. Link

```bash
gcc -I./include your_program.c -L./build/linux/lib -lutil -o your_program
```

## Make Targets

```makefile
make all            # build static and shared libraries
make static         # build libutil.a
make shared         # build libutil.so / libutil.dylib
make test           # build and run all tests
make test-<module>  # run one module's tests (e.g. make test-argparse)
make clean          # remove the build directory
make doc            # serve documentation at localhost:8000
make doc-html       # build documentation into build/docs
make clang          # generate compile_commands.json for tooling
make format         # run clang-format over include, src, test
make docker         # build and enter the Docker container
make version        # show the library version
make help           # show the help message
```

## Documentation

Documentation is built with MkDocs Material. Running `make doc` creates a `.venv` from `docs/requirements.txt` if needed and serves the site at `http://localhost:8000`; `make doc-html` builds it into `build/docs`.

## License

MIT License, Copyright (C) 2025 - 2026 Yixiang Qiu

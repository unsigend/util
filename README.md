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

### Key Features

- **Modular Design**: Each module is independent and can be used separately
- **Cross-Platform**: Works Unix System like Linux, macOS.
- **C++ Compatible**: All modules are compatible with C++ code
- **MIT Licensed**: Free to use in both open-source and commercial projects
- **Zero Dependencies**: No external dependencies required
- **Modern C**: Written in modern C with clean, maintainable code

## Documentation

**[Documentation](https://unsigend.github.io/util)** - Complete API reference and usage guide

## Quick Start

Each module is a single header in `include/` plus a single source in `src/`:
copy the pair into your project, or build the whole library with make.

```bash
git clone https://github.com/unsigend/util.git
cd util
make all        # build/<os>/lib/libutil.a and libutil.{so,dylib}
make test       # build and run all unit tests
make help       # list every target
```

Build options live in `mk/config.mk` (`DEBUG`, `SAN`, `LIB_NAME`), and can be
overridden per command, e.g. `make DEBUG=0 all`.

## Why Util?

- **Simplicity**: Each module is designed to be simple to use while providing powerful features
- **Modularity**: Use only what you need, reducing code bloat
- **Maintainability**: Clean, well-documented code that's easy to understand and modify
- **Reliability**: Thoroughly tested with comprehensive unit tests
- **Community**: Open to contributions and improvements

## Contributing

Contributions are welcome! Whether it's:

- Bug reports
- Feature requests
- Documentation improvements
- Code contributions

Please feel free to:

1. Open an issue to discuss proposed changes
2. Fork the repository
3. Submit a pull request

## License

This project is licensed under the [MIT License](https://github.com/unsigend/util/blob/main/LICENSE).
Copyright (C) 2025 - 2026 Yixiang Qiu

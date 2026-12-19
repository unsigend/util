---
title: "iniparse: INI file parser and writer for C"
description: >-
  iniparse is a small INI file parser and writer for C with a FILE-like API:
  load, get, set, unset and atomically write INI files, or create new ones.
  One .h and one .c file.
keywords: INI parser C, INI file reader C, INI writer C, config file parser C, ini library
---
# iniparse

`iniparse` is a minimal INI file parser and writer with a `FILE`-like interface. It supports reading, modifying, and writing INI files. The single header is `iniparse.h`.

An `iniFILE` handle is obtained via `iniparse_load`, `iniparse_open` or `iniparse_create` and must be released with `iniparse_close`. All strings stored in the handle are heap-allocated and valid for the lifetime of the handle.

!!! info "Use it on its own"
    Copy `include/iniparse.h` and `src/iniparse.c` into your project. It only
    uses standard C11, no extra flags are needed.

## Example

```c
#include <iniparse.h>
#include <stdio.h>

int main(void)
{
    /* read and modify an existing file */
    struct iniFILE *fp = iniparse_load("app.ini");
    if (!fp)
        return 1;

    const char *name = iniparse_get(fp, "user", "name");
    if (name)
        printf("user.name = %s\n", name);

    iniparse_set(fp, "server", "port", "8080");
    iniparse_unset(fp, "server", "debug");
    iniparse_write(fp);
    iniparse_close(fp);

    /* create a new file from scratch */
    struct iniFILE *cfg = iniparse_create("new.ini");
    if (!cfg)
        return 1;
    iniparse_set(cfg, "server", "host", "localhost");
    iniparse_set(cfg, "server", "port", "80");
    iniparse_write(cfg);
    iniparse_close(cfg);

    return 0;
}
```

Given this `app.ini`:

```ini
; application settings
[user]
name = alice

[server]
port = 80
debug = true
```

the program prints `user.name = alice`, then rewrites `app.ini` as:

```ini
[user]
	name=alice
[server]
	port=8080
```

and creates `new.ini` with a `[server]` section holding `host` and `port`.

!!! note
    Writing regenerates the file from the parsed data. Comments, blank lines
    and the original spacing are not preserved.

## Conventions

- Lines beginning with `;` or `#` are comments and are ignored
- Sections are declared as `[section name]`; text after the closing `]` is ignored
- Entries have the form `key = value`; everything after the first `=` is the value, so `;` and `#` inside a value are kept
- A line with a key but no `=` stores the key with no value: `iniparse_get` returns NULL and `iniparse_has` returns 1
- Whitespace around section names, keys, and values is stripped
- Entries before the first section belong to the global section, named `""`
- A section that appears more than once is merged; a key that appears more than once keeps its last value
- LF and CRLF line endings and a leading UTF-8 byte order mark are accepted
- A section header without a closing `]` is an error

## Structs

### `iniFILE`

Handle representing an INI file. Fields are managed internally and should not be modified directly.

### `ini_sec`

Represents a section. Contains the section name and its associated entries. Managed internally.

### `ini_entry`

Represents a single key/value pair within a section. Managed internally.

## Functions

### Lifecycle

#### `iniparse_load`

```c
struct iniFILE *iniparse_load(const char *filename);
```

Opens and parses an existing INI file in one call, the same as `iniparse_open` followed by `iniparse_parse`. Returns a heap-allocated handle on success, NULL if the file cannot be read or does not parse.

**Parameters**

- `filename` — path to the INI file to load

#### `iniparse_open`

```c
struct iniFILE *iniparse_open(const char *filename);
```

Reads an existing INI file into memory. Returns a heap-allocated handle on success, NULL on error. An empty file is valid. Call `iniparse_parse` before any get/set operations.

**Parameters**

- `filename` — path to the INI file to open

#### `iniparse_create`

```c
struct iniFILE *iniparse_create(const char *filename);
```

Creates an empty in-memory INI handle associated with the given filename. No file is opened or created on disk. Use `iniparse_set` to populate it, then `iniparse_write` to persist. Returns NULL on error.

**Parameters**

- `filename` — path that will be used when `iniparse_write` is called

#### `iniparse_parse`

```c
int iniparse_parse(struct iniFILE *fp);
```

Parses the file content into the in-memory structure. Must be called after `iniparse_open` before any get/set operations. Returns 0 on success, -1 on a malformed section header or allocation failure.

Parsing consumes the file content read by `iniparse_open`, so calling it again, or on a handle from `iniparse_create`, is a no-op and returns 0.

#### `iniparse_close`

```c
void iniparse_close(struct iniFILE *fp);
```

Releases all resources held by the handle including all heap-allocated strings. Must be called when the handle is no longer needed.

### Read / Write

#### `iniparse_get`

```c
const char *iniparse_get(struct iniFILE *fp, const char *sec, const char *key);
```

Returns the value for the given section and key, or NULL if not found or the key has no value. The returned pointer is valid until the key is set again, unset, or the handle is closed.

**Parameters**

- `sec` — section name, `""` for the global section
- `key` — key name within that section

#### `iniparse_has`

```c
int iniparse_has(struct iniFILE *fp, const char *sec, const char *key);
```

Returns 1 if the key exists in the section, 0 if not. Use it to tell a key with no value from a missing one.

#### `iniparse_set`

```c
int iniparse_set(struct iniFILE *fp, const char *sec, const char *key,
                 const char *val);
```

Sets the value for a key. If the key exists it is updated in place. If the key or section does not exist they are created. `val` may be NULL to store a key with no value, and may be a pointer returned by `iniparse_get`. Returns 0 on success, -1 on error.

#### `iniparse_unset`

```c
int iniparse_unset(struct iniFILE *fp, const char *sec, const char *key);
```

Removes a key/value pair from the section. The section itself is kept, even when it becomes empty. Returns 0 on success, -1 if the key is not found.

### Persist

#### `iniparse_write`

```c
int iniparse_write(struct iniFILE *fp);
```

Writes the in-memory state back to `fp->filename` atomically: the content goes to `<filename>.lock` first, and only when every write succeeded is the lock file renamed over the target. On any error the lock file is removed and the original file is left untouched. Global keys are written first, without a section header; keys with no value are written without `=`. Returns the number of bytes written on success, -1 on error.

#### `iniparse_writeto`

```c
int iniparse_writeto(struct iniFILE *fp, const char *filename);
```

Writes the in-memory state to the given file atomically. The original `fp->filename` is not affected. Returns the number of bytes written on success, -1 on error.

### Print

#### `iniparse_fprint`

```c
int iniparse_fprint(struct iniFILE *fp, FILE *stream);
```

Writes all entries to `stream` in the format `section.key=value`. Returns the number of bytes written, -1 on error.

#### `iniparse_sprint`

```c
int iniparse_sprint(struct iniFILE *fp, char *buf);
```

Writes all entries to `buf` in the format `section.key=value`. No bounds checking, prefer `iniparse_snprint`. Returns the number of bytes written.

#### `iniparse_snprint`

```c
int iniparse_snprint(struct iniFILE *fp, char *buf, size_t bufsz);
```

Same as `iniparse_sprint` but writes at most `bufsz` bytes, including the terminating `'\0'`. Always returns the number of bytes that would have been written regardless of truncation, consistent with `snprintf` semantics: call it with `buf` NULL and `bufsz` 0 to get the size to allocate.

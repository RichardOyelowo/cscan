# cscan

cscan recursively scans files and directories, counting lines, words, and characters. It is a small C program built on raw POSIX calls — `opendir`, `readdir`, `stat`, `fgets` — with no external dependencies.

I wrote it to learn directory traversal and file I/O in C, and to have a `wc`-like tool that handles directories without piping through `find`.

## Quick start

```bash
make
./main <file-or-directory> [<file-or-directory>...]
```

Examples:

```bash
./main src/main.c
./main src/
./main file1.c file2.c dir/
```

## Building

```bash
make
```

The Makefile uses `-Wall -Wextra -g`. The binary is `main` in the project root.

## Project structure

```
include/scanner.h   # ScanResults struct and scan_file prototype
src/scanner.c       # Line/word/char counting logic
src/main.c          # CLI, directory traversal, argument handling
```

## Known limitations

- Fixed 100-byte buffer in `scan_file`. Long lines are split across reads, so word counts on very long lines may be off by one at the boundary.
- No flags. Output format is fixed.
- Error messages go to stdout, not stderr.
- Does not follow symlinks (treats them as regular files if `S_ISREG` passes, skips otherwise).
- No test suite.
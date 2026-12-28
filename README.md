# cscan

[![CI](https://github.com/RichardOyelowo/cscan/actions/workflows/ci.yml/badge.svg)](https://github.com/RichardOyelowo/cscan/actions/workflows/ci.yml)

Line, word, and byte counts for files and whole directory trees. `wc` that walks directories itself, in about 150 lines of C11 on POSIX calls (`opendir`, `readdir`, `lstat`, `fread`) with no dependencies.

```
$ cscan src include
       4       22      279 src/scanner.c
     113      348     2805 src/main.c
      15       25      228 include/scanner.h
     132      395     3312 total
```

## Build and run

```bash
make
./cscan <file-or-directory>...
```

Exit status is 0 when every path was counted, 1 if any path failed (the rest are still counted), and 2 for a usage error. Errors go to stderr, counts to stdout, so `cscan dir 2>/dev/null | sort -n` works.

## How counting works

Files are read in 64 KiB chunks with `fread`. Newlines are counted per byte. A word is a run of non-whitespace, and the in-word state carries across chunk boundaries, so a word split by the buffer edge counts once. Bytes come from what `fread` returned, not `strlen`, so NUL bytes in binary files count and do not stop the scan.

Directories are walked recursively. Symlinks are reported on stderr and skipped, never followed, so a link cycle cannot make the walk run forever. Sockets, FIFOs, and devices are skipped the same way.

## Tests

```bash
make test
```

`tests/run.sh` builds inputs and compares every count against `wc -l -w -c`: plain text, an empty file, no trailing newline, a word longer than the read buffer, mixed whitespace, NUL bytes, a nested directory with a total line, a symlink, a missing path, and the usage error. CI runs it on Ubuntu with `-Werror`; the same suite passes on macOS with clang.

## Limitations

- Byte counts only; there is no character count for multibyte encodings.
- Output format is fixed and there are no flags.

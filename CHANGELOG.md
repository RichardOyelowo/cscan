# Changelog

## [0.5.0] - 2026-12-28

### Fixed

- Counting uses `fread` in 64 KiB chunks instead of `fgets`, so a line longer than the buffer is counted once and NUL bytes in binary files neither stop the scan nor skew the byte count.
- Errors go to stderr. Exit status is 1 if any path failed and 2 for a usage error.
- Symlinks are reported and skipped instead of followed, so a link cycle cannot make the walk run forever.

### Changed

- The binary is `cscan` and prints `wc`-style columns with a total line for several files.
- `tests/run.sh` compares every count against `wc` on generated inputs; CI runs it on Ubuntu and macOS with `-Werror`.
- The committed binary is no longer in the tree.

## [0.4.0] - 2026-10-10

Recursive directory scanning with per-file line, word, and character counts.

#!/bin/sh
# Compares cscan against wc on generated inputs. Exits non-zero on the first mismatch.
set -eu

BIN=${BIN:-./cscan}
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT
fail=0

check() {
    # $1 label, $2 path. Compare the three numbers wc prints to the ones cscan prints.
    expected=$(wc -l -w -c "$2" | awk '{print $1, $2, $3}')
    actual=$("$BIN" "$2" | awk 'NR==1 {print $1, $2, $3}')
    if [ "$expected" = "$actual" ]; then
        echo "ok   $1 ($actual)"
    else
        echo "FAIL $1: wc said '$expected', cscan said '$actual'"
        fail=1
    fi
}

printf 'hello world\nsecond line\n' > "$TMP/plain.txt"
check "plain text" "$TMP/plain.txt"

: > "$TMP/empty.txt"
check "empty file" "$TMP/empty.txt"

printf 'no trailing newline' > "$TMP/nonl.txt"
check "no trailing newline" "$TMP/nonl.txt"

# One word longer than the 64 KiB read buffer, then a line that straddles it.
head -c 70000 /dev/zero | tr '\0' 'a' > "$TMP/longword.txt"
printf '\nword' >> "$TMP/longword.txt"
check "word longer than the buffer" "$TMP/longword.txt"

printf '  leading\ttabs\t\tand   runs  \n\n\n' > "$TMP/spaces.txt"
check "mixed whitespace and blank lines" "$TMP/spaces.txt"

printf 'a\0b c\n\0\0d\n' > "$TMP/binary.bin"
check "NUL bytes inside words and lines" "$TMP/binary.bin"

mkdir -p "$TMP/dir/sub"
printf 'a b\n' > "$TMP/dir/one.txt"
printf 'c d e\nf\n' > "$TMP/dir/sub/two.txt"
total=$("$BIN" "$TMP/dir" | awk '$4=="total" {print $1, $2, $3}')
if [ "$total" = "3 6 12" ]; then
    echo "ok   directory walk with total ($total)"
else
    echo "FAIL directory walk: expected '3 6 12', got '$total'"
    fail=1
fi

ln -s one.txt "$TMP/dir/link.txt"
if "$BIN" "$TMP/dir" 2>&1 >/dev/null | grep -q "symlink skipped"; then
    echo "ok   symlink skipped, not followed"
else
    echo "FAIL symlink should be reported and skipped"
    fail=1
fi

if "$BIN" "$TMP/does-not-exist" >/dev/null 2>"$TMP/err"; then
    echo "FAIL missing file should exit non-zero"
    fail=1
elif grep -q "does-not-exist" "$TMP/err"; then
    echo "ok   missing file reported on stderr with exit 1"
else
    echo "FAIL missing file error not on stderr"
    fail=1
fi

if "$BIN" >/dev/null 2>&1; then
    echo "FAIL no arguments should exit 2"
    fail=1
else
    echo "ok   usage error without arguments"
fi

exit $fail

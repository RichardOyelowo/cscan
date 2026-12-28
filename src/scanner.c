#include <ctype.h>
#include <stdio.h>
#include "../include/scanner.h"

/* Counts newlines, words, and bytes in fixed-size chunks. Word state is
 * carried across chunk boundaries, so a word split by the buffer edge is
 * still counted once. Bytes are counted from fread, so NUL bytes count. */
ScanResults scan_file(FILE *file, char *buffer, size_t size) {
    ScanResults result = {0, 0, 0};
    int in_word = 0;
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, size, file)) > 0) {
        result.bytes_count += (long)bytes_read;

        for (size_t i = 0; i < bytes_read; i++) {
            unsigned char c = (unsigned char)buffer[i];
            if (c == '\n')
                result.lines_count++;

            if (isspace(c)) {
                in_word = 0;
            } else if (!in_word) {
                result.word_count++;
                in_word = 1;
            }
        }
    }
    return result;
}

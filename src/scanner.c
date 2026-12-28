#include <ctype.h>
#include <linux/limits.h>
#include <string.h>
#include <stddef.h>
#include <stdio.h>
#include "../include/scanner.h"


ScanResults scan_file(FILE *file, char *buffer, size_t size) {
    ScanResults result = {0, 0, 0};

    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, size, file)) > 0) {
        result.bytes_count += bytes_read;

        int in_word = 0;
        
        for (size_t i = 0; i < bytes_read; i++) {
            if (buffer[i] == '\n') {
                result.lines_count++;

            } else if (!isspace((unsigned char)buffer[i])) {
                if (in_word == 0) {
                    result.word_count++;
                    in_word = 1;
                } 
            } else {
                in_word = 0;
            }
        }

    }
    return result;
}

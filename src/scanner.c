#include <ctype.h>
#include <linux/limits.h>
#include <string.h>
#include <stddef.h>
#include <stdio.h>
#include "../include/scanner.h"


ScanResults scan_file(FILE *file, char *buffer, size_t size) {
    ScanResults result = {0, 0, 0};

    printf("\n...... Scanning ......\n\n");

    char *current = buffer;

    while (fgets(buffer, size, file) != NULL) {
        result.char_count += strlen(buffer);
        result.lines_count++;

        int i = 0;
        int in_word = 0;
        
        while (buffer[i] != '\0') {

            if (!isspace(buffer[i])) {
                if (in_word == 0) {
                    result.word_count++;
                    in_word = 1;
                } 
            } else {
                in_word = 0;
            }

            i++;
        }
    }
    return result;
}

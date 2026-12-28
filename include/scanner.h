#ifndef SCANNER_H
#define SCANNER_H

#include <stdio.h>

typedef struct {
    int lines_count;
    int word_count;
    int bytes_count;
} ScanResults;

ScanResults scan_file(FILE *file, char *buffer, size_t size);


#endif

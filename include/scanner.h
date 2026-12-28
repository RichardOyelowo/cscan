#ifndef SCANNER_H
#define SCANNER_H

#include <stdio.h>

typedef struct {
    long lines_count;
    long word_count;
    long bytes_count;
} ScanResults;

ScanResults scan_file(FILE *file, char *buffer, size_t size);

#endif

#include <stdio.h>
#include "../include/scanner.h"


int main(int argc,  char *argv[]){
    char buffer[100];
    ScanResults result;

    if (argc < 2) {
        printf("\n----- error: Missing Filename in args -----\n");
        
        return 0;
    }
    FILE *file = fopen(argv[1], "r");

    if (!file) {
        printf("File Issues/Error");
        return 0;
    }

    result = scan_file(file, buffer, sizeof(buffer));

    printf("char: %d\nlines: %d\nwords: %d\n", result.char_count, result.lines_count, result.word_count);
    return 0;
}

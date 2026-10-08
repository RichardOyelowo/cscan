#include "../include/scanner.h"
#include <stdio.h>
#include <string.h>

int process_file(char *file, ScanResults *result) {
    char buffer[100];
    FILE *tmp = fopen(file, "r");

    if (!tmp)
        return 1;

    *result = scan_file(tmp, buffer, sizeof(buffer));
    
    fclose(tmp);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("\n----- error: Missing Filename in args -----\n");
        return 0;
    }

    printf("\n...... Scanning ......");
    ScanResults result[argc - 1];

    for (int i = 0; i < argc - 1; i++) {
        // file handling and result printing
        if (process_file(argv[i+1], &result[i]) == 0) {
            printf("\nFile %d: %s\nLine Count: %d\nWord Count: %d\nChar Count: %d\n",
                i, argv[i + 1],result[i].lines_count,
                result[i].word_count,result[i].char_count);
        } else {
            printf("\n--e:'%s' scan failed--\n", argv[i + 1]);
        }

    }

    return 0;
}

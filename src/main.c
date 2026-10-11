#include "../include/scanner.h"
#include <sys/stat.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>


int process_file(char *file, ScanResults *result) {
    char buffer[100];
    FILE *tmp = fopen(file, "r");

    if (!tmp)
        return 1;

    *result = scan_file(tmp, buffer, sizeof(buffer));
    
    fclose(tmp);
    return 0;
}

int process_dir(char *path) {
    DIR *dir = opendir(path);
    struct dirent *tmp;

    if (!dir) {
        printf("\n--- e:error scanning directory----\n");
        return 1;
    }

    while ((tmp = readdir(dir)) != NULL) {
        ScanResults file_result;
        char *fullpath;
        struct stat path_info;

        // checks for non file and dir returns
        if (strcmp(tmp->d_name, ".") == 0 || strcmp(tmp->d_name, "..") == 0)
            continue;
                
        if (asprintf(&fullpath, "%s/%s", path, tmp->d_name) == -1) {
            printf("\n----- e:error creating path -----\n");
            continue;
        }

        if (stat(fullpath, &path_info) != 0) {
            free(fullpath);
            continue;
        }

        if (S_ISDIR(path_info.st_mode)) {
            process_dir(fullpath);
            free(fullpath);
            continue;
        }

        if (!S_ISREG(path_info.st_mode)) {
            free(fullpath);
            continue;
        }

        if (process_file(fullpath, &file_result) == 0) {
            printf("\nFile %s:\nLine Count: %d\nWord Count: %d\nChar Count: %d\n",
                fullpath,file_result.lines_count,file_result.word_count,file_result.char_count);
        }
        free(fullpath);
    }
    closedir(dir);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("\n----- e: Missing Filename in args -----\n");
        return 0;
    }

    printf("\n...... Scanning ......");
    ScanResults result[argc - 1];
    struct stat path_data;

    for (int i = 0; i < argc - 1; i++) {
        if (stat(argv[i+1], &path_data) != 0) {
            continue;
        }

        if (S_ISDIR(path_data.st_mode)) {
            process_dir(argv[i+1]);
            continue;
        }

        if (process_file(argv[i+1], &result[i]) == 0) {
            printf("\nFile %s\nLine Count: %d\nWord Count: %d\nChar Count: %d\n",
                argv[i + 1],result[i].lines_count,
                result[i].word_count,result[i].char_count);
        } 
        else {
            printf("\n--e:'%s' scan failed--\n", argv[i + 1]);
        }

    }

    return 0;
}

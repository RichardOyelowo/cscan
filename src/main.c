#define _GNU_SOURCE
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "../include/scanner.h"

#define CHUNK 65536

static ScanResults totals;
static int file_count;
static int failures;

static void print_result(const char *path, const ScanResults *r) {
    printf("%8ld %8ld %8ld %s\n", r->lines_count, r->word_count, r->bytes_count, path);
}

static int process_file(const char *path) {
    static char buffer[CHUNK];
    FILE *fp = fopen(path, "rb");
    if (!fp) {
        fprintf(stderr, "cscan: %s: %s\n", path, strerror(errno));
        failures++;
        return 1;
    }

    ScanResults r = scan_file(fp, buffer, sizeof(buffer));
    if (ferror(fp)) {
        fprintf(stderr, "cscan: %s: read error\n", path);
        fclose(fp);
        failures++;
        return 1;
    }
    fclose(fp);

    print_result(path, &r);
    totals.lines_count += r.lines_count;
    totals.word_count += r.word_count;
    totals.bytes_count += r.bytes_count;
    file_count++;
    return 0;
}

static void process_path(const char *path);

static void process_dir(const char *path) {
    DIR *dir = opendir(path);
    if (!dir) {
        fprintf(stderr, "cscan: %s: %s\n", path, strerror(errno));
        failures++;
        return;
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        char *full = NULL;
        if (asprintf(&full, "%s/%s", path, entry->d_name) == -1) {
            fprintf(stderr, "cscan: out of memory\n");
            failures++;
            continue;
        }
        process_path(full);
        free(full);
    }
    closedir(dir);
}

/* lstat, not stat: a symlink is reported and skipped rather than followed,
 * so a link cycle cannot make the walk run forever. */
static void process_path(const char *path) {
    struct stat st;
    if (lstat(path, &st) != 0) {
        fprintf(stderr, "cscan: %s: %s\n", path, strerror(errno));
        failures++;
        return;
    }
    if (S_ISLNK(st.st_mode)) {
        fprintf(stderr, "cscan: %s: symlink skipped\n", path);
        return;
    }
    if (S_ISDIR(st.st_mode)) {
        process_dir(path);
        return;
    }
    if (S_ISREG(st.st_mode)) {
        process_file(path);
        return;
    }
    fprintf(stderr, "cscan: %s: not a regular file\n", path);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "usage: cscan <file-or-directory>...\n");
        return 2;
    }

    for (int i = 1; i < argc; i++)
        process_path(argv[i]);

    if (file_count > 1)
        print_result("total", &totals);

    return failures ? 1 : 0;
}

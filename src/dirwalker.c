#include "dirwalker.h"
#include <stdlib.h>
#include <ftw.h>
#include <string.h>
#include <stdio.h>

static char** files_list;
static int files_list_size = 0;
static int current_file = 0;

static void _realloc() {
    files_list = realloc(files_list, sizeof(char*) * files_list_size);
}

static int _walk(const char* path, const struct stat __attribute__((unused)) *sb, int typeflag) {
    fprintf(stderr, "%s\n", path);
    if (typeflag == FTW_F) {
        char* ext = strrchr(path, '.');
        if (ext) {
            int is_img = 0;

            is_img |= !strcasecmp(ext, ".jpg");
            is_img |= !strcasecmp(ext, ".png");
            is_img |= !strcasecmp(ext, ".jpeg");
            if (is_img) {
                files_list[current_file] = strdup(path);
                current_file++;
                if (current_file >= files_list_size) {
                    files_list_size *= 2;
                    _realloc();
                }
            }
        }
    }
    return 0;
}

char** walkDir(const char* dir) {
    files_list_size = 64;
    current_file = 0;
    files_list = malloc(sizeof(char*) * files_list_size);
    if(ftw(dir, _walk, 2048)) {
    	perror("DIR Walker");
    }
    files_list[current_file] = 0;
    return files_list;
}

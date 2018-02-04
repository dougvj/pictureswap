#include <stdio.h>
#include <stdlib.h>
#include "pictureswap.h"



void printUsage() {
    fprintf(stderr, "%s",
        "Usage:\n"
        "   picswapper <dir> <time>\n"
        "       dir - Directory where the images are\n"
        "       time - Time between cycles in seconds\n"
    );
    exit(1);
}

int main(int argc, char** argv) {
    if (argc != 3)
        printUsage();
    char* dir = argv[1];
    int time = atoi(argv[2]);
    startPictureSwap(dir, time);
    return 0;
}


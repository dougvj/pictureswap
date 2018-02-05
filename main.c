#include <stdio.h>
#include <stdlib.h>
#include "pictureswap.h"
#include <string.h>


void printUsage() {
    fprintf(stderr, "%s",
        "Usage:\n"
        "   picswapper <dir> <delay_time> <transition_time> <select_mode>\n"
        "       dir - Directory where the images are\n"
        "       delay_time - Time between picture cycles in seconds\n"
	"       transition_time - Time of transition animation\n"
	"       select_mode - One of 'random', 'sequential', 'shuffle'\n"
    );
    exit(1);
}

int main(int argc, char** argv) {
    if (argc != 5)
        printUsage();
    char* dir = argv[1];
    int delay_time = atoi(argv[2]);
    int transition_time = atoi(argv[3]);
    if (delay_time < transition_time) {
    	fprintf(stderr, "Transition time cannot be greater than delay time\n");
	printUsage();
    }
    char* mode = argv[4];
    int next_img_mode;
    if (strcmp(mode, "random") == 0) {
        next_img_mode = MODE_RANDOM;
    } else if (strcmp(mode, "sequential") == 0) {
        next_img_mode = MODE_SEQUENTIAL;
    } else if (strcmp(mode, "shuffle") == 0) {
        next_img_mode = MODE_SHUFFLE;
    } else {
        fprintf(stderr, "Unknown mode '%s'\n", mode);
	printUsage();
    }

    startPictureSwap(dir, delay_time, transition_time, next_img_mode);
    return 0;
}


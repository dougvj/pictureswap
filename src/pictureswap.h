#ifndef PICTURESWAP_H
#define PICTURESWAP_H
#include <stdbool.h>

typedef enum {
  PS_NEXT_IMAGE_MODE_SHUFFLE,
  PS_NEXT_IMAGE_MODE_RANDOM,
  PS_NEXT_IMAGE_MODE_SEQUENTIAL
} PictureSwapNextImageMode;

const char* PictureSwap_getPictureSwapNextImgModeStr(
    PictureSwapNextImageMode mode);

typedef struct PictureSwap PictureSwap;

PictureSwap* PictureSwap_create(unsigned int delay_time,
                                unsigned int transition_time,
                                PictureSwapNextImageMode next_img_mode);

void PictureSwap_loadImages(PictureSwap* ps, const char* dir);

bool PictureSwap_loop(PictureSwap* ps);

void PictureSwap_delete(PictureSwap* ps);

#endif

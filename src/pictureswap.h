#ifndef PICTURESWAP_H
#define PICTURESWAP_H

#define MODE_SHUFFLE 0x0
#define MODE_RANDOM 0x1
#define MODE_SEQUENTIAL 0x2
void startPictureSwap(const char* dir,
                      unsigned int delay_time,
                      unsigned int transition_time,
                      int next_img_mode);

#endif

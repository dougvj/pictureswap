#include "pictureswap.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <fcntl.h>
#include <time.h>
#include <unistd.h>
#include "dirwalker.h"

#define MAX(a, b) a > b ? b : a
#define MIN(a, b) b > a ? b : a

typedef struct {
  unsigned int delay_time;
  unsigned int transition_time;
  char** images;
  int num_images;
  int next_img_mode;
  int next_image_file;
  SDL_Window* window;
  SDL_Renderer* renderer;
  SDL_Texture* current_image;
  SDL_Texture* next_image;
  int display_w, display_h;
  Uint32 last_cycle_time;
  int transition_type;
} PictureSwap;

#define NUM_TYPES 6

void loadImages(PictureSwap* ps, const char* dir) {
  ps->num_images = 0;
  ps->images = walkDir(dir);
  for (; ps->images[ps->num_images] != 0; ps->num_images++)
    ;
  ps->next_image_file = ps->num_images;
  fprintf(stderr, "Found %u images\n", ps->num_images);
}

void shuffleImages(PictureSwap* ps) {
  for (int i = 0; i < ps->num_images; i++) {
    int swap_target = rand() % ps->num_images;
    char* image_swap = ps->images[swap_target];
    ps->images[swap_target] = ps->images[i];
    ps->images[i] = image_swap;
  }
}

void setAspectRatioAndCenter(PictureSwap* ps, SDL_Rect* src, SDL_Rect* dst) {
  double imageAspect = src->h / (double)src->w;
  double screenAspect = ps->display_h / (double)ps->display_w;
  if (imageAspect > screenAspect) {
    dst->h = ps->display_h;
    dst->w = ps->display_w * screenAspect / imageAspect;
  } else {
    dst->w = ps->display_w;
    dst->h = ps->display_h * imageAspect / screenAspect;
  }
  dst->x = dst->x + (ps->display_w - dst->w) / 2;
  dst->y = dst->y + (ps->display_h - dst->h) / 2;
}

void aspectRatio(PictureSwap* ps,
                 SDL_Texture* image,
                 double __attribute((unused)) scale) {
  SDL_Rect src, dst;
  int next_image_w, next_image_h;
  SDL_QueryTexture(image, NULL, NULL, &next_image_w, &next_image_h);
  src.x = 0;
  src.y = 0;
  // If we are in the last second, render our second image
  // Okay now we set the source and destination for the next image
  //(if we want to fade it for transistions for example)
  src.w = next_image_w;
  src.h = next_image_h;
  // Calculate the scale
  // Our scale is whatever percentage of time we are in the last second before
  // transition This puts the image at a si
  dst.x = 0;
  dst.y = 0;
  setAspectRatioAndCenter(ps, &src, &dst);
  int transparency = 255;
  // Transparancy doesn't seem to work for me, but here it is
  SDL_SetTextureAlphaMod(image, transparency);
  double angle = 360;
  SDL_RenderCopyEx(ps->renderer, image, &src, &dst, angle, NULL, SDL_FLIP_NONE);
}

void spinInFromCenter(PictureSwap* ps, SDL_Texture* image, double scale) {
  SDL_Rect src, dst;
  int next_image_w, next_image_h;
  SDL_QueryTexture(image, NULL, NULL, &next_image_w, &next_image_h);
  src.x = 0;
  src.y = 0;
  // If we are in the last second, render our second image
  // Okay now we set the source and destination for the next image
  //(if we want to fade it for transistions for example)
  src.w = next_image_w;
  src.h = next_image_h;
  // Calculate the scale
  // Our scale is whatever percentage of time we are in the last second before
  // transition

  // This puts the image at a si
  dst.x = ps->display_w / 2 - (ps->display_w * scale / 2);
  dst.y = ps->display_h / 2 - (ps->display_h * scale / 2);
  dst.w = ps->display_w * scale;
  dst.h = ps->display_h * scale;
  setAspectRatioAndCenter(ps, &src, &dst);
  int transparency = 255 * scale;
  // Transparancy doesn't seem to work for me, but here it is
  SDL_SetTextureAlphaMod(image, transparency);
  double angle = 360 * scale;
  SDL_RenderCopyEx(ps->renderer, image, &src, &dst, angle, NULL, SDL_FLIP_NONE);
}

void checkerIn(PictureSwap* ps, SDL_Texture* image, double scale) {
  SDL_Rect src, dst;
  int next_image_w, next_image_h;
  SDL_QueryTexture(image, NULL, NULL, &next_image_w, &next_image_h);
  src.x = 0;
  src.y = 0;
  // If we are in the last second, render our second image
  // Okay now we set the source and destination for the next image
  //(if we want to fade it for transistions for example)
  src.w = next_image_w;
  src.h = next_image_h;
  // Calculate the scale
  // Our scale is whatever percentage of time we are in the last second before
  // transition This puts the image at a si
  dst.x = ps->display_w / 2 - (ps->display_w * scale / 2);
  dst.y = ps->display_h / 2 - (ps->display_h * scale / 2);
  dst.w = ps->display_w * scale;
  dst.h = ps->display_h * scale;
  setAspectRatioAndCenter(ps, &src, &dst);
  int transparency = 255 * scale;
  // Transparancy doesn't seem to work for me, but here it is
  SDL_SetTextureAlphaMod(image, transparency);
  double angle = 360 * scale;
  SDL_RenderCopyEx(ps->renderer, image, &src, &dst, angle, NULL, SDL_FLIP_NONE);
}

void phaseIn(PictureSwap* ps, SDL_Texture* image, double scale) {
  SDL_Rect src, dst;
  int next_image_w, next_image_h;
  SDL_QueryTexture(image, NULL, NULL, &next_image_w, &next_image_h);
  src.x = 0;
  src.y = 0;
  // If we are in the last second, render our second image
  // Okay now we set the source and destination for the next image
  //(if we want to fade it for transistions for example)
  src.w = next_image_w;
  src.h = next_image_h;
  // Calculate the scale
  // Our scale is whatever percentage of time we are in the last second before
  // transition This puts the image at a si
  dst.x = ps->display_w / 2 - (ps->display_w * scale / 2);
  dst.y = ps->display_h / 2 - (ps->display_h * scale / 2);
  dst.w = ps->display_w * scale;
  dst.h = ps->display_h * scale;
  setAspectRatioAndCenter(ps, &src, &dst);
  int transparency = 255 * scale;
  // Transparancy doesn't seem to work for me, but here it is
  SDL_SetTextureAlphaMod(image, transparency);
  double angle = 360 * scale;
  SDL_RenderCopyEx(ps->renderer, image, &src, &dst, angle, NULL, SDL_FLIP_NONE);
}

void fadeIn(PictureSwap* ps, SDL_Texture* image, double scale) {
  SDL_Rect src, dst;
  int next_image_w, next_image_h;
  SDL_QueryTexture(image, NULL, NULL, &next_image_w, &next_image_h);
  src.x = 0;
  src.y = 0;
  // If we are in the last second, render our second image
  // Okay now we set the source and destination for the next image
  //(if we want to fade it for transistions for example)
  src.w = next_image_w;
  src.h = next_image_h;
  // This puts the image at a si
  dst.x = ps->display_w - (ps->display_w);
  dst.y = ps->display_h - (ps->display_h);
  dst.w = ps->display_w;
  dst.h = ps->display_h;
  setAspectRatioAndCenter(ps, &src, &dst);
  int transparency = 255 * scale;
  // Transparancy doesn't seem to work for me, but here it is
  SDL_SetTextureAlphaMod(image, transparency);
  double angle = 360;
  SDL_RenderCopyEx(ps->renderer, image, &src, &dst, angle, NULL, SDL_FLIP_NONE);
}

void shiftInUp(PictureSwap* ps, SDL_Texture* image, double scale) {
  SDL_Rect src, dst;
  int next_image_w, next_image_h;
  SDL_QueryTexture(image, NULL, NULL, &next_image_w, &next_image_h);
  src.x = 0;
  src.y = 0;
  // Okay now we set the source and destination for the next image
  //(if we want to fade it for transistions for example)
  src.w = next_image_w;
  src.h = next_image_h;
  // Calculate the scale
  // Our scale is whatever percentage of time we are in the last second before
  // transition
  dst.x = ps->display_w - (ps->display_w);
  dst.y = ps->display_h - (ps->display_h * scale);
  dst.w = ps->display_w;
  dst.h = ps->display_h;
  setAspectRatioAndCenter(ps, &src, &dst);
  int transparency = 255 * scale;
  // Transparancy doesn't seem to work for me, but here it is
  SDL_SetTextureAlphaMod(image, transparency);
  double angle = 360;
  SDL_RenderCopyEx(ps->renderer, image, &src, &dst, angle, NULL, SDL_FLIP_NONE);
}

void shiftInRight(PictureSwap* ps, SDL_Texture* image, double scale) {
  SDL_Rect src, dst;
  int next_image_w, next_image_h;
  SDL_QueryTexture(image, NULL, NULL, &next_image_w, &next_image_h);
  src.x = 0;
  src.y = 0;
  // If we are in the last second, render our second image
  // Okay now we set the source and destination for the next image
  //(if we want to fade it for transistions for example)
  src.w = next_image_w;
  src.h = next_image_h;
  // Calculate the scale
  // Our scale is whatever percentage of time we are in the last second before
  // transition This puts the image at a si
  dst.x = ps->display_w - (ps->display_w * scale);
  dst.y = ps->display_h - (ps->display_h);
  dst.w = ps->display_w;
  dst.h = ps->display_h;
  setAspectRatioAndCenter(ps, &src, &dst);
  int transparency = 255 * scale;
  // Transparancy doesn't seem to work for me, but here it is
  SDL_SetTextureAlphaMod(image, transparency);
  double angle = 360;
  SDL_RenderCopyEx(ps->renderer, image, &src, &dst, angle, NULL, SDL_FLIP_NONE);
}

void shiftInDown(PictureSwap* ps, SDL_Texture* image, double scale) {
  SDL_Rect src, dst;
  int next_image_w, next_image_h;
  SDL_QueryTexture(image, NULL, NULL, &next_image_w, &next_image_h);
  src.x = 0;
  src.y = 0;
  // If we are in the last second, render our second image
  // Okay now we set the source and destination for the next image
  //(if we want to fade it for transistions for example)
  src.w = next_image_w;
  src.h = next_image_h;
  // Calculate the scale
  // Our scale is whatever percentage of time we are in the last second before
  // transition This puts the image at a si
  dst.x = (ps->display_w) - (ps->display_w);
  dst.y = (ps->display_h * scale) - (ps->display_h);
  dst.w = ps->display_w;
  dst.h = ps->display_h;
  setAspectRatioAndCenter(ps, &src, &dst);
  int transparency = 255 * scale;
  // Transparancy doesn't seem to work for me, but here it is
  SDL_SetTextureAlphaMod(image, transparency);
  double angle = 360;
  SDL_RenderCopyEx(ps->renderer, image, &src, &dst, angle, NULL, SDL_FLIP_NONE);
}

void shiftInLeft(PictureSwap* ps, SDL_Texture* image, double scale) {
  SDL_Rect src, dst;
  int next_image_w, next_image_h;
  SDL_QueryTexture(image, NULL, NULL, &next_image_w, &next_image_h);
  src.x = 0;
  src.y = 0;
  // If we are in the last second, render our second image
  // Okay now we set the source and destination for the next image
  //(if we want to fade it for transistions for example)
  src.w = next_image_w;
  src.h = next_image_h;
  // This puts the image at a si
  dst.x = (ps->display_w * scale) - (ps->display_w);
  dst.y = (ps->display_h) - (ps->display_h);
  dst.w = ps->display_w;
  dst.h = ps->display_h;
  setAspectRatioAndCenter(ps, &src, &dst);
  int transparency = 255 * scale;
  // Transparancy doesn't seem to work for me, but here it is
  SDL_SetTextureAlphaMod(image, transparency);
  double angle = 360;
  SDL_RenderCopyEx(ps->renderer, image, &src, &dst, angle, NULL, SDL_FLIP_NONE);
}

void boomerangIn(PictureSwap* ps, SDL_Texture* image, double scale) {
  SDL_Rect src, dst;
  int next_image_w, next_image_h;
  SDL_QueryTexture(image, NULL, NULL, &next_image_w, &next_image_h);
  src.x = 0;
  src.y = 0;
  // If we are in the last second, render our second image
  // Okay now we set the source and destination for the next image
  //(if we want to fade it for transistions for example)
  src.w = next_image_w;
  src.h = next_image_h;
  // Calculate the scale
  // Our scale is whatever percentage of time we are in the last second before
  // transition
  double angle = 360 * scale;
  // This puts the image at a si
  dst.x = (ps->display_w / 2 - (ps->display_w * scale / 2)) * log(8) * scale;
  dst.y = (ps->display_h / 2 - (ps->display_h * scale / 2)) *
          cos(scale * M_PI) * scale;
  setAspectRatioAndCenter(ps, &src, &dst);
  dst.w *= scale;
  dst.h *= scale;
  int transparency = 255;
  // Transparancy doesn't seem to work for me, but here it is
  SDL_SetTextureAlphaMod(image, transparency);
  SDL_RenderCopyEx(ps->renderer, image, &src, &dst, angle, NULL, SDL_FLIP_NONE);
}

void renderStill(PictureSwap* ps, SDL_Texture* image) {
  int current_image_w, current_image_h;
  SDL_QueryTexture(image, NULL, NULL, &current_image_w, &current_image_h);
  SDL_Rect src, dst;
  // //This grabs the entire image
  src.x = 0;
  src.y = 0;
  src.w = current_image_w;  // Grab the whole image, image_x and image_y are the
                            // image size
  src.h = current_image_h;

  // //Note that this is going to be distorted. We need to find the offsets to
  // maintin aspect ratio
  // //This puts it to the entire display
  dst.x = 0;
  dst.y = 0;
  setAspectRatioAndCenter(ps, &src, &dst);

  // This just makes the current image show only
  SDL_RenderCopy(ps->renderer, image, &src, &dst);
}

Uint32 getLastTransitionTime(PictureSwap* ps) {
  return SDL_GetTicks() - ps->last_cycle_time;
}

int renderImages(PictureSwap* ps) {
  // Last transition time is the time in ms since our last transition
  Uint32 last_cycle_time = getLastTransitionTime(ps);
  // Total time is the time we have to show an image
  Uint32 delay_time = ps->delay_time * 1000;
  Uint32 transition_time = ps->transition_time * 1000;
  // This is the number of milliseconds since the last transition. You can
  // use it to

  if (last_cycle_time > delay_time - transition_time) {
    double scale = (last_cycle_time - (delay_time - transition_time)) /
                   (double)transition_time;
    scale = MAX(scale, 1.0);
    double inverse_scale = 1.0 - scale;
    // Animate the exit of the current image
    switch (ps->transition_type) {
      case 6:
        aspectRatio(ps, ps->current_image, inverse_scale);
        break;
      case 1:
        shiftInUp(ps, ps->current_image, inverse_scale);
        break;
      case 2:
        shiftInLeft(ps, ps->current_image, inverse_scale);
        break;
      case 3:
        shiftInRight(ps, ps->current_image, inverse_scale);
        break;
      case 4:
        spinInFromCenter(ps, ps->current_image, inverse_scale);
        break;
      case 5:
        shiftInDown(ps, ps->current_image, inverse_scale);
        break;
      case 0:
        boomerangIn(ps, ps->current_image, inverse_scale);
        break;
    }

    switch (ps->transition_type) {
      case 6:
        aspectRatio(ps, ps->next_image, scale);
        break;
      case 1:
        shiftInUp(ps, ps->next_image, scale);
        break;
      case 2:
        shiftInLeft(ps, ps->next_image, scale);
        break;
      case 3:
        shiftInRight(ps, ps->next_image, scale);
        break;
      case 4:
        spinInFromCenter(ps, ps->next_image, scale);
        break;
      case 5:
        shiftInDown(ps, ps->next_image, scale);
        break;
      case 0:
        boomerangIn(ps, ps->next_image, scale);
        break;
    }
  } else {
    renderStill(ps, ps->current_image);
  }

  // If the last transition time is greater than the time set by the user on
  // the command line
  if (last_cycle_time > delay_time) {
    ps->transition_type = rand() % NUM_TYPES;
    return 1;  // We return 1 to indicate the next image should become the
               // current image
  } else
    return 0;
}

char* getNextImage(PictureSwap* ps) {
  int which;
  if (ps->next_img_mode == MODE_RANDOM) {
    // This just randomly grabs the next image. Is that what we want?
    which = rand() % ps->num_images;
  } else {
    if (ps->next_image_file == ps->num_images) {
      ps->next_image_file = 0;
      if (ps->next_img_mode == MODE_SHUFFLE)
        shuffleImages(ps);
    }
    which = ps->next_image_file++;
  }
  return ps->images[which];
}

#define MAX_RPI_TEXTURE GL_MAX_TEXTURE_SIZE

void loadNextImage(PictureSwap* ps, char* next_image) {
  fprintf(stderr, "Loading image to texture: %s\n", next_image);
  if (ps->current_image) {
    SDL_DestroyTexture(ps->current_image);
  }
  ps->current_image = ps->next_image;
#ifdef RPI
  char* resized_img = NULL;
  size_t len = strlen(next_image);
  const char suffix[] = ".resized.jpeg";
  size_t suffix_len = sizeof(suffix) if (len > suffix_len &&
                                         strcmp(&(next_image[len - suffix_len]),
                                                ".resized.jpeg") != 0) {
    asprintf(&resized_img, "%s.resized.jpeg", next_image);
    // Check if file exists
    //
    if (access(resized_img, F_OK) != 0) {
      fprintf(stderr, "Resizing image to %s\n", resized_img);
      char* convert_cmd;
      asprintf(&convert_cmd,
               "convert \"%s\" -auto-orient -resize %ux%u\\> \"%s\"",
               next_image, MAX_RPI_TEXTURE, MAX_RPI_TEXTURE, resized_img);
      system(convert_cmd);
      free(convert_cmd);
      fprintf(stderr, "Resize Complete\n");
      // Changne permissions
      char* cmd;
      asprintf(&cmd, "chmod 777 \"%s\"", resized_img);
      int ret = system(cmd);
      free(cmd);
      if (ret == 0) {
        asprintf(&cmd, "rm -f \"%s\"", next_image);
        system(cmd);
        free(cmd);
      }
    }
    next_image = resized_img;
  }
  else {
    fprintf(stderr, "Skipping resize\n");
  }
#endif
  ps->next_image = IMG_LoadTexture(ps->renderer, next_image);
  if (!ps->next_image) {
    fprintf(stderr, "Unable to create texture from image. %s\n",
            IMG_GetError());
    exit(1);
  }
  SDL_SetTextureBlendMode(ps->next_image, SDL_BLENDMODE_BLEND);
#ifdef RPI
  free(resized_img);
#endif
}

void startPictureSwap(const char* dir,
                      unsigned int delay_time,
                      unsigned int transition_time,
                      int next_img_mode) {
  srand(time(NULL));
  PictureSwap* ps = malloc(sizeof(PictureSwap));
  loadImages(ps, dir);
  ps->next_img_mode = next_img_mode;
  if (SDL_Init(SDL_INIT_VIDEO) < 0) {
    fprintf(stderr, "Couldn't initialize SDL: %s\n", SDL_GetError());
    exit(1);
  }
  SDL_GL_SetSwapInterval(1);
  SDL_ShowCursor(SDL_DISABLE);
  IMG_Init(IMG_INIT_JPG | IMG_INIT_PNG | IMG_INIT_TIF);
  SDL_DisplayMode mode;
  SDL_GetCurrentDisplayMode(0, &mode);
  ps->next_img_mode = next_img_mode;
  ps->delay_time = delay_time;
  ps->transition_time = transition_time;
  ps->display_w = mode.w;
  ps->display_h = mode.h;
  if (SDL_CreateWindowAndRenderer(mode.w, mode.h, SDL_WINDOW_FULLSCREEN,
                                  &(ps->window), &(ps->renderer))) {
    fprintf(stderr, "Couldn't create window and renderer: %s\n",
            SDL_GetError());
    exit(1);
  }
  SDL_SetRenderDrawBlendMode(ps->renderer, SDL_BLENDMODE_BLEND);
  SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");
  SDL_Event event;
  ps->current_image = NULL;
  ps->transition_type = rand() % NUM_TYPES;
  // Now we load the first two images
  loadNextImage(ps, getNextImage(ps));
  loadNextImage(ps, getNextImage(ps));
  ps->last_cycle_time = SDL_GetTicks();

  do {
    SDL_SetRenderDrawColor(ps->renderer, 0x00, 0x00, 0x00, 0x00);
    SDL_RenderClear(ps->renderer);
    int load_next_image = renderImages(ps);
    SDL_RenderPresent(ps->renderer);
    if (load_next_image) {
      ps->last_cycle_time = SDL_GetTicks();
      loadNextImage(ps, getNextImage(ps));
    }
    SDL_PollEvent(&event);
    // Check for escape
    if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) {
      break;
    }
  } while (event.type != SDL_QUIT);
  SDL_DestroyTexture(ps->current_image);
  SDL_DestroyTexture(ps->next_image);
  SDL_DestroyRenderer(ps->renderer);
  SDL_DestroyWindow(ps->window);
  SDL_Quit();
}

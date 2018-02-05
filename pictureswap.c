#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "dirwalker.h"
#include <time.h>

typedef struct {
    unsigned int time;
    char** files;
    int num_files;
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* current_image;
    SDL_Texture* next_image;
    int display_w, display_h;
    Uint32 last_transition_time;
    int transition_type;
} PictureSwap;

int type_num = 7;

void loadFiles(PictureSwap* ps, const char* dir) {
    ps->num_files = 0;
    ps->files = walkDir(dir);
    for(; ps->files[ps->num_files] != 0; ps->num_files++);
}

Uint32 getLastTransitionTime(PictureSwap* ps) {
    return SDL_GetTicks() - ps->last_transition_time;
}

int renderImages(PictureSwap* ps) {
    int current_image_w, current_image_h;
    SDL_QueryTexture(ps->current_image, NULL, NULL, &current_image_w, &current_image_h);
    //Last transition time is the time in ms since our last transition
    Uint32 last_transition_time = getLastTransitionTime(ps);
    //Total time is the time we have to show an image
    Uint32 total_time = ps->time * 1000;
    //This is the number of milliseconds since the last transition. You can
    //use it to

    SDL_Rect src, dst;
    //How this works is the src and dst has x, y, w, h and you fill the src
    //with the section you want to grab from the src image and the dst is the
    //area on the display you want to put that section, so you can map
    //pixels arbitrarily. Note that the w and h shoudl have the same ratio
    //to not distort

    // //This grabs the entire image
    src.x = 0;
    src.y = 0;
    src.w = current_image_w; // Grab the whole image, image_x and image_y are the image size
    src.h = current_image_h;

    // //Note that this is going to be distorted. We need to find the offsets to maintin aspect ratio
    // //This puts it to the entire display
    dst.x = 0;
    dst.y = 0;
    setAspectRatio(ps, &src, &dst);

    //This just makes the current image show only
    SDL_RenderCopy(ps->renderer, ps->current_image, &src, &dst);

    switch (ps->transition_type) {
        case 6:
            aspectRatio(ps, last_transition_time, total_time);
            break;
        case 1:
            shiftInUp(ps, last_transition_time, total_time);
            break;
        case 2:
            shiftInLeft(ps, last_transition_time, total_time);
            break;
        case 3:
            shiftInRight(ps, last_transition_time, total_time);
            break;
        case 4:
            spinInFromCenter(ps, last_transition_time, total_time);
            break;
        case 5:
            shiftInDown(ps, last_transition_time, total_time);
            break;
       case 0:
            boomerangIn(ps, last_transition_time, total_time);
            break;
        default:
            SDL_RenderCopy(ps->renderer, ps->next_image, &src, &dst);
            break;
    }
    
    //If the last transition time is greater than the time set by the user on the command line
    if (last_transition_time > total_time) {
        ps->transition_type = rand() % type_num;
        return 1; //We return 1 to indicate the next image should become the current image
    } else
        return 0;
}

void aspectRatio(PictureSwap* ps, Uint32 last_transition_time, Uint32 total_time) {
    SDL_Rect src, dst;
    int next_image_w, next_image_h;
    SDL_QueryTexture(ps->next_image, NULL, NULL, &next_image_w, &next_image_h);
    src.x = 0;
    src.y = 0;
    //If we are in the last second, render our second image
    if (last_transition_time > total_time - 1000) {
        //Okay now we set the source and destination for the next image
        //(if we want to fade it for transistions for example)
        src.w = next_image_w;
        src.h = next_image_h;
        //Calculate the scale
        //Our scale is whatever percentage of time we are in the last second before transition
        double scale = (last_transition_time - (total_time - 1000)) / 1000.0;
        
        //This puts the image at a si
        dst.x = 0;
        dst.y = 0;
        setAspectRatio(ps, &src, &dst);
        int transparency = 255;
        //Transparancy doesn't seem to work for me, but here it is
        SDL_SetTextureAlphaMod(ps->next_image, transparency);
        double angle = 360;
        SDL_RenderCopyEx(ps->renderer, ps->next_image, &src, &dst, angle, NULL, SDL_FLIP_NONE);
    }
}

void setAspectRatio(PictureSwap* ps, SDL_Rect* src, SDL_Rect* dst) {
    double imageAspect = src->h / (double)src->w;
    double screenAspect = ps->display_h / (double)ps->display_w;
    if(imageAspect > screenAspect) { 
        dst->h = ps->display_h;
        dst->w = ps->display_w * screenAspect/imageAspect;
    } else {
        dst->w = ps->display_w;
        dst->h = ps->display_h * imageAspect/screenAspect;
    }
}

void spinInFromCenter(PictureSwap* ps, Uint32 last_transition_time, Uint32 total_time) {
    SDL_Rect src, dst;
    int next_image_w, next_image_h;
    SDL_QueryTexture(ps->next_image, NULL, NULL, &next_image_w, &next_image_h);
    src.x = 0;
    src.y = 0;
    //If we are in the last second, render our second image
    if (last_transition_time > total_time - 1000) {
        //Okay now we set the source and destination for the next image
        //(if we want to fade it for transistions for example)
        src.w = next_image_w;
        src.h = next_image_h;
        //Calculate the scale
        //Our scale is whatever percentage of time we are in the last second before transition
        double scale = (last_transition_time - (total_time - 1000)) / 1000.0;
        //This puts the image at a si
        dst.x = ps->display_w / 2 - (ps->display_w * scale / 2);
        dst.y = ps->display_h / 2 - (ps->display_h * scale / 2);
        dst.w = ps->display_w  * scale;
        dst.h = ps->display_h  * scale;
        int transparency = 255 * scale;
        //Transparancy doesn't seem to work for me, but here it is
        SDL_SetTextureAlphaMod(ps->next_image, transparency);
        double angle = 360 * scale;
        SDL_RenderCopyEx(ps->renderer, ps->next_image, &src, &dst, angle, NULL, SDL_FLIP_NONE);
    }
}

void checkerIn(PictureSwap* ps, Uint32 last_transition_time, Uint32 total_time) {
    SDL_Rect src, dst;
    int next_image_w, next_image_h;
    SDL_QueryTexture(ps->next_image, NULL, NULL, &next_image_w, &next_image_h);
    src.x = 0;
    src.y = 0;
    //If we are in the last second, render our second image
    if (last_transition_time > total_time - 1000) {
        //Okay now we set the source and destination for the next image
        //(if we want to fade it for transistions for example)
        src.w = next_image_w;
        src.h = next_image_h;
        //Calculate the scale
        //Our scale is whatever percentage of time we are in the last second before transition
        double scale = (last_transition_time - (total_time - 1000)) / 1000.0;
        //This puts the image at a si
        dst.x = ps->display_w / 2 - (ps->display_w * scale / 2);
        dst.y = ps->display_h / 2 - (ps->display_h * scale / 2);
        dst.w = ps->display_w  * scale;
        dst.h = ps->display_h  * scale;
        int transparency = 255 * scale;
        //Transparancy doesn't seem to work for me, but here it is
        SDL_SetTextureAlphaMod(ps->next_image, transparency);
        double angle = 360 * scale;
        SDL_RenderCopyEx(ps->renderer, ps->next_image, &src, &dst, angle, NULL, SDL_FLIP_NONE);
    }
}

void phaseIn(PictureSwap* ps, Uint32 last_transition_time, Uint32 total_time) {
    SDL_Rect src, dst;
    int next_image_w, next_image_h;
    SDL_QueryTexture(ps->next_image, NULL, NULL, &next_image_w, &next_image_h);
    src.x = 0;
    src.y = 0;
    //If we are in the last second, render our second image
    if (last_transition_time > total_time - 1000) {
        //Okay now we set the source and destination for the next image
        //(if we want to fade it for transistions for example)
        src.w = next_image_w;
        src.h = next_image_h;
        //Calculate the scale
        //Our scale is whatever percentage of time we are in the last second before transition
        double scale = (last_transition_time - (total_time - 1000)) / 1000.0;
        //This puts the image at a si
        dst.x = ps->display_w / 2 - (ps->display_w * scale / 2);
        dst.y = ps->display_h / 2 - (ps->display_h * scale / 2);
        dst.w = ps->display_w  * scale;
        dst.h = ps->display_h  * scale;
        int transparency = 255 * scale;
        //Transparancy doesn't seem to work for me, but here it is
        SDL_SetTextureAlphaMod(ps->next_image, transparency);
        double angle = 360 * scale;
        SDL_RenderCopyEx(ps->renderer, ps->next_image, &src, &dst, angle, NULL, SDL_FLIP_NONE);
    }
}

void fadeIn(PictureSwap* ps, Uint32 last_transition_time, Uint32 total_time) {
    SDL_Rect src, dst;
    int next_image_w, next_image_h;
    SDL_QueryTexture(ps->next_image, NULL, NULL, &next_image_w, &next_image_h);
    src.x = 0;
    src.y = 0;
    //If we are in the last second, render our second image
    if (last_transition_time > total_time - 1000) {
        //Okay now we set the source and destination for the next image
        //(if we want to fade it for transistions for example)
        src.w = next_image_w;
        src.h = next_image_h;
        //Calculate the scale
        //Our scale is whatever percentage of time we are in the last second before transition
        double scale = (last_transition_time - (total_time - 1000)) / 1000.0;
        //This puts the image at a si
        dst.x = ps->display_w - (ps->display_w);
        dst.y = ps->display_h - (ps->display_h);
        dst.w = ps->display_w  ;
        dst.h = ps->display_h  ;
        int transparency = 255 * scale;
        //Transparancy doesn't seem to work for me, but here it is
        SDL_SetTextureAlphaMod(ps->next_image, transparency);
        double angle = 360;
        SDL_RenderCopyEx(ps->renderer, ps->next_image, &src, &dst, angle, NULL, SDL_FLIP_NONE);
    }
}

void shiftInUp(PictureSwap* ps, Uint32 last_transition_time, Uint32 total_time) {
    SDL_Rect src, dst;
    int next_image_w, next_image_h;
    SDL_QueryTexture(ps->next_image, NULL, NULL, &next_image_w, &next_image_h);
    src.x = 0;
    src.y = 0;
    //If we are in the last second, render our second image
    if (last_transition_time > total_time - 1000) {
        //Okay now we set the source and destination for the next image
        //(if we want to fade it for transistions for example)
        src.w = next_image_w;
        src.h = next_image_h;
        //Calculate the scale
        //Our scale is whatever percentage of time we are in the last second before transition
        double scale = (last_transition_time - (total_time - 1000)) / 1000.0;
        //This puts the image at a si
        dst.x = ps->display_w - (ps->display_w);
        dst.y = ps->display_h - (ps->display_h * scale);
        dst.w = ps->display_w  ;
        dst.h = ps->display_h  ;
        int transparency = 255 * scale;
        //Transparancy doesn't seem to work for me, but here it is
        SDL_SetTextureAlphaMod(ps->next_image, transparency);
        double angle = 360;
        SDL_RenderCopyEx(ps->renderer, ps->next_image, &src, &dst, angle, NULL, SDL_FLIP_NONE);
    }
}

void shiftInRight(PictureSwap* ps, Uint32 last_transition_time, Uint32 total_time) {
    SDL_Rect src, dst;
    int next_image_w, next_image_h;
    SDL_QueryTexture(ps->next_image, NULL, NULL, &next_image_w, &next_image_h);
    src.x = 0;
    src.y = 0;
    //If we are in the last second, render our second image
    if (last_transition_time > total_time - 1000) {
        //Okay now we set the source and destination for the next image
        //(if we want to fade it for transistions for example)
        src.w = next_image_w;
        src.h = next_image_h;
        //Calculate the scale
        //Our scale is whatever percentage of time we are in the last second before transition
        double scale = (last_transition_time - (total_time - 1000)) / 1000.0;
        //This puts the image at a si
        dst.x = ps->display_w - (ps->display_w * scale);
        dst.y = ps->display_h - (ps->display_h);
        dst.w = ps->display_w  ;
        dst.h = ps->display_h  ;
        int transparency = 255 * scale;
        //Transparancy doesn't seem to work for me, but here it is
        SDL_SetTextureAlphaMod(ps->next_image, transparency);
        double angle = 360;
        SDL_RenderCopyEx(ps->renderer, ps->next_image, &src, &dst, angle, NULL, SDL_FLIP_NONE);
    }
}

void shiftInDown(PictureSwap* ps, Uint32 last_transition_time, Uint32 total_time) {
    SDL_Rect src, dst;
    int next_image_w, next_image_h;
    SDL_QueryTexture(ps->next_image, NULL, NULL, &next_image_w, &next_image_h);
    src.x = 0;
    src.y = 0;
    //If we are in the last second, render our second image
    if (last_transition_time > total_time - 1000) {
        //Okay now we set the source and destination for the next image
        //(if we want to fade it for transistions for example)
        src.w = next_image_w;
        src.h = next_image_h;
        //Calculate the scale
        //Our scale is whatever percentage of time we are in the last second before transition
        double scale = (last_transition_time - (total_time - 1000)) / 1000.0;
        //This puts the image at a si
        dst.x = (ps->display_w) - (ps->display_w);
        dst.y = (ps->display_h * scale) - (ps->display_h);
        dst.w = ps->display_w  ;
        dst.h = ps->display_h  ;
        int transparency = 255 * scale;
        //Transparancy doesn't seem to work for me, but here it is
        SDL_SetTextureAlphaMod(ps->next_image, transparency);
        double angle = 360;
        SDL_RenderCopyEx(ps->renderer, ps->next_image, &src, &dst, angle, NULL, SDL_FLIP_NONE);
    }
}

void shiftInLeft(PictureSwap* ps, Uint32 last_transition_time, Uint32 total_time) {
    SDL_Rect src, dst;
    int next_image_w, next_image_h;
    SDL_QueryTexture(ps->next_image, NULL, NULL, &next_image_w, &next_image_h);
    src.x = 0;
    src.y = 0;
    //If we are in the last second, render our second image
    if (last_transition_time > total_time - 1000) {
        //Okay now we set the source and destination for the next image
        //(if we want to fade it for transistions for example)
        src.w = next_image_w;
        src.h = next_image_h;
        //Calculate the scale
        //Our scale is whatever percentage of time we are in the last second before transition
        double scale = (last_transition_time - (total_time - 1000)) / 1000.0;
        //This puts the image at a si
        dst.x = (ps->display_w * scale) - (ps->display_w);
        dst.y = (ps->display_h) - (ps->display_h);
        dst.w = ps->display_w  ;
        dst.h = ps->display_h  ;
        int transparency = 255 * scale;
        //Transparancy doesn't seem to work for me, but here it is
        SDL_SetTextureAlphaMod(ps->next_image, transparency);
        double angle = 360;
        SDL_RenderCopyEx(ps->renderer, ps->next_image, &src, &dst, angle, NULL, SDL_FLIP_NONE);
    }
}

void boomerangIn(PictureSwap* ps, Uint32 last_transition_time, Uint32 total_time) {
    SDL_Rect src, dst;
    int next_image_w, next_image_h;
    SDL_QueryTexture(ps->next_image, NULL, NULL, &next_image_w, &next_image_h);
    src.x = 0;
    src.y = 0;
    //If we are in the last second, render our second image
    if (last_transition_time > total_time - 1000) {
        //Okay now we set the source and destination for the next image
        //(if we want to fade it for transistions for example)
        src.w = next_image_w;
        src.h = next_image_h;
        //Calculate the scale
        //Our scale is whatever percentage of time we are in the last second before transition
        double scale = (last_transition_time - (total_time - 1000)) / 1000.0;
        if (scale > 1) scale = 1;
        double angle = 360 * scale;
        //This puts the image at a si
        dst.x = (ps->display_w / 2 - (ps->display_w * scale / 2)) * log(last_transition_time) * scale;
        dst.y = (ps->display_h / 2 - (ps->display_h * scale / 2)) * cos(total_time) * scale;
        setAspectRatio(ps, &src, &dst);
        dst.w *= scale;
        dst.h *= scale;
        int transparency = 255;
        //Transparancy doesn't seem to work for me, but here it is
        SDL_SetTextureAlphaMod(ps->next_image, transparency);
        SDL_RenderCopyEx(ps->renderer, ps->next_image, &src, &dst, angle, NULL, SDL_FLIP_NONE);
    }
}

char* getNextImage(PictureSwap* ps) {
    //This just randomly grabs the next image. Is that what we want?
    int which = rand() % ps->num_files;
    return ps->files[which];
}


void loadNextImage(PictureSwap* ps, char* next_image) {
    if (ps->current_image) {
        SDL_DestroyTexture(ps->current_image);
    }
    ps->current_image = ps->next_image;
    ps->next_image = IMG_LoadTexture(ps->renderer, next_image);
    SDL_SetTextureBlendMode(ps->next_image, SDL_BLENDMODE_BLEND);
}

void startPictureSwap(const char* dir, unsigned int delay_time) {

    srand(time(NULL));
    PictureSwap* ps = malloc(sizeof(PictureSwap));
    loadFiles(ps, dir);
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "Couldn't initialize SDL: %s\n", SDL_GetError());
	exit(1);
    }
    IMG_Init(IMG_INIT_JPG|IMG_INIT_PNG|IMG_INIT_TIF);
    SDL_DisplayMode mode;
    SDL_GetCurrentDisplayMode(0, &mode);
    ps->time = delay_time;
    ps->display_w = mode.w;
    ps->display_h = mode.h;
    if (SDL_CreateWindowAndRenderer(mode.w, mode.h, SDL_WINDOW_FULLSCREEN,
                                               &(ps->window), &(ps->renderer))) {
        fprintf(stderr, "Couldn't create window and renderer: %s\n", SDL_GetError());
	exit(1);
    }
    SDL_SetRenderDrawBlendMode(ps->renderer, SDL_BLENDMODE_BLEND);
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");
    SDL_Event event;
    ps->next_image = NULL;
    ps->current_image = NULL;
    ps->transition_type = rand() % type_num;
    //Now we load the first two images
    loadNextImage(ps, getNextImage(ps));
    loadNextImage(ps, getNextImage(ps));

    do {
        SDL_SetRenderDrawColor(ps->renderer, 0x00, 0x00, 0x00, 0x00);
        SDL_RenderClear(ps->renderer);
        int load_next_image = renderImages(ps);
        SDL_RenderPresent(ps->renderer);
        if (load_next_image) {
            char* next_image = getNextImage(ps);
            loadNextImage(ps, next_image);
            ps->last_transition_time = SDL_GetTicks();
        }
        SDL_PollEvent(&event);
    } while (event.type != SDL_QUIT);
    SDL_DestroyTexture(ps->current_image);
    SDL_DestroyTexture(ps->next_image);
    SDL_DestroyRenderer(ps->renderer);
    SDL_DestroyWindow(ps->window);
    SDL_Quit();
}



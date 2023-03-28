#include <assert.h>
#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/inotify.h>
#include <unistd.h>
#include <pthread.h>
#include "pictureswap.h"

typedef struct {
  unsigned int transition_time;
  unsigned int delay_time;
  PictureSwapNextImageMode mode;
  const char* dir;
} parameters;

static void printUsage(void) {
  fprintf(
      stderr, "%s",
      "Usage:\n"
      "   pictureswap\n"
      "       --dir (-d) - Directory where the images are\n"
      "       --delay-time -y - Time between picture cycles in seconds\n"
      "       --transition-time -t - Time of transition animation\n"
      "       --next-img-mode -n - One of 'random', 'sequential', 'shuffle'\n");
  exit(1);
}

void parseArguments(char** argv, parameters* params) {
  char* arg = argv[0];
  for (int argc = 0; arg != NULL; argc += 2, arg = argv[argc]) {
    char* next_arg = argv[argc + 1];
    if (next_arg == NULL) {
      fprintf(stderr, "Unknown argument: %s\n", arg);
      printUsage();
    }
    if (strcmp(arg, "--transition-time") == 0 || strcmp(arg, "-t") == 0) {
      params->transition_time = atoi(next_arg);
    } else if (strcmp(arg, "--delay-time") == 0 || strcmp(arg, "-y") == 0) {
      params->delay_time = atoi(next_arg);
    } else if (strcmp(arg, "--next-img-mode") == 0 || strcmp(arg, "-n") == 0) {
      if (strcmp(next_arg, "random") == 0) {
        params->mode = PS_NEXT_IMAGE_MODE_RANDOM;
      } else if (strcmp(next_arg, "sequential") == 0) {
        params->mode = PS_NEXT_IMAGE_MODE_SEQUENTIAL;
      } else if (strcmp(next_arg, "shuffle") == 0) {
        params->mode = PS_NEXT_IMAGE_MODE_SHUFFLE;
      } else {
        fprintf(stderr, "Unknown mode '%s'\n", next_arg);
        printUsage();
      }
    } else if (strcmp(arg, "--dir") == 0 || strcmp(arg, "-d") == 0) {
      params->dir = next_arg;
    } else {
      fprintf(stderr, "Unknown parameter '%s'\n", arg);
      printUsage();
    }
  }
}

typedef struct {
  const char* dir;
  bool* changed_flag;
} watch_thread_params;

void* watchDir(watch_thread_params* wt_params) {
  const char* dir = wt_params->dir;
  bool* changed_flag = wt_params->changed_flag;
  // Use inotify interface
  int fd = inotify_init();
  assert(fd >= 0);
  int wd = inotify_add_watch(fd, dir,
                             IN_MOVE | IN_CREATE | IN_DELETE | IN_CLOSE_WRITE);
  assert(wd >= 0);
  char buf[4096] __attribute__((aligned(__alignof__(struct inotify_event))));
  const struct inotify_event* event;
  ssize_t len;
  char* ptr;
  for (;;) {
    len = read(fd, buf, sizeof(buf));
    if (len == -1 && errno != EAGAIN) {
      perror("read");
      exit(EXIT_FAILURE);
    }
    if (len <= 0) {
      continue;
    }
    for (ptr = buf; ptr < buf + len;
         ptr += sizeof(struct inotify_event) + event->len) {
      event = (const struct inotify_event*)ptr;
      // If end with .resized.jpeg, then we ignore
      size_t len = strlen(event->name);
      const char suffix[] = ".resized.jpeg";
      size_t suffix_len = sizeof(suffix) - 1;
      if (len < suffix_len ||
          strcmp(&(event->name[len - suffix_len]), suffix) != 0) {
        if (event->mask & IN_CREATE) {
          *changed_flag = true;
        } else if (event->mask & IN_DELETE) {
          *changed_flag = true;
        }
        fprintf(stderr, "Changed %s\n", event->name);
      } else {
        fprintf(stderr, "Ignoring %s\n", event->name);
      }
    }
  }
  return NULL;
}

int main(int __attribute__((__unused__)) argc, char** argv) {
  parameters params;
  parseArguments(&(argv[1]), &params);
  pthread_t watch_thread;
  PictureSwap* ps = PictureSwap_create(params.delay_time,
                                       params.transition_time, params.mode);
  assert(ps);
  bool dir_changed = false;
  watch_thread_params wt_params = (watch_thread_params){
    .dir = params.dir,
    .changed_flag = &dir_changed,
  };
  pthread_create(&(watch_thread), NULL, (void*(*)(void*))(watchDir), &wt_params);
  PictureSwap_loadImages(ps, params.dir);
  while (PictureSwap_loop(ps)) {
    if (dir_changed) {
      dir_changed = false;
      PictureSwap_loadImages(ps, params.dir);
    }
  }
  PictureSwap_delete(ps);
  pthread_cancel(watch_thread);
  pthread_join(watch_thread, NULL);
  return 0;
}

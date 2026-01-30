# pictureswap

A fullscreen slideshow application with animated transitions, built with SDL2.
Displays images from a directory with various transition effects including
fading, sliding, spinning, and more. Automatically watches the image directory
for changes using inotify.

## Dependencies

- SDL2
- SDL2_image
- OpenGL
- Meson build system

On Debian/Ubuntu:
```
sudo apt install libsdl2-dev libsdl2-image-dev libgl-dev meson
```

On Arch Linux:
```
sudo pacman -S sdl2 sdl2_image mesa meson
```

## Building

```
meson setup build
meson compile -C build
```

For Raspberry Pi (enables image resizing for texture size limits):
```
meson setup build -Drpi=true
meson compile -C build
```

## Usage

```
pictureswap --dir <image_directory> [options]
```

### Options

| Option | Short | Description |
|---|---|---|
| `--dir` | `-d` | Directory containing images |
| `--delay-time` | `-y` | Time between picture cycles in seconds |
| `--transition-time` | `-t` | Duration of transition animation in seconds |
| `--next-img-mode` | `-n` | Image ordering: `random`, `sequential`, or `shuffle` |

### Example

```
pictureswap -d ~/Pictures -y 10 -t 2 -n shuffle
```

Press `Escape` or close the window to quit.

## Install

```
meson install -C build
```

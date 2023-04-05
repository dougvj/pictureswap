project('photswap', 'c',
  default_options: ['warning_level=3', 'werror=true', 'b_lto=true'])

add_project_arguments('-D_GNU_SOURCE', language : 'c')
if get_option('debug')
  add_project_arguments('-DENABLE_DEBUG', language : 'c')
endif

if get_option('rpi')
  add_project_arguments('-DRPI', language : 'c')
endif

cc = meson.get_compiler('c')
dependencies = [
  dependency('sdl2'),
  dependency('SDL2_image'),
  dependency('gl'),
  dependency('threads'),
  cc.find_library('m')
]


sources = files([
  'src/dirwalker.c',
  'src/pictureswap.c',
  'src/main.c',
])

includes = ['src']


executable('pictureswap',
  sources,
  dependencies: dependencies,
  include_directories: includes,
  install: true,
)


cmake_minimum_required(VERSION 3.20)

project(luno VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2 SDL2_image SDL2_ttf)

add_library(yyjson STATIC third_party/yyjson/yyjson.c)
target_include_directories(yyjson PUBLIC third_party/yyjson)

add_executable(luno main.c
src/animations/animation.c
src/assets/assets.c
src/camera/camera.c
src/entity/entity.c
src/input/input.c
src/map/map.c
src/platform/logger.c
src/platform/platform.c
src/render/render.c
src/trigger/trigger.c
src/utils/memory.c
src/utils/string.c
)

target_include_directories(luno PRIVATE src)

target_compile_options(luno PRIVATE $<$<C_COMPILER_ID:GNU,Clang>:
-Wall
-Wextra
-pedantic-errors
-Werror=implicit-function-declaration
>
)

target_link_libraries(luno PRIVATE PkgConfig::SDL2 yyjson m)

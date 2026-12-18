#ifndef ASSETS_H_
#define ASSETS_H_
#include "../platform/platform.h"

typedef struct {
    texture_t *texture;
    int width;
    int height;
} asset_texture_t;

typedef struct {
    font_t *font;
} asset_font_t;

void assets_init(void);

void assets_put(const char *key, texture_t *t);

texture_t* assets_get_texture(renderer_t *r, const char *path);

int assets_has_texture(const char *path);

int assets_unload_texture(const char *path);

void assets_put_font(font_t* f);

font_t* assets_get_font(const char *path);

int assets_unload_font(const char *path);

void assets_shutdown(void);

#endif

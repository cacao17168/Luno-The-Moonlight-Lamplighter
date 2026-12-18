#ifndef RENDER_H_
#define RENDER_H_
#include "../platform/platform.h"
#include "../assets/assets.h"
#include "../map/map.h"
#include "../camera/camera.h"

int render_init(renderer_t *r);

void render_begin();

void render_end();

int render_map(const map_t *m, const char *bg, const camera_t *cam);

int render_entity();

int render_text();

#endif

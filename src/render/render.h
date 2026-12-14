#ifndef RENDER_H_
#define RENDER_H_
#include "../platform/platform.h"
#include "../assets/assets.h"

int render_init(renderer_t *r);

void render_begin();

void render_end();

int render_map();

int render_entity();

int render_anim();

int render_world();

int render_text();

#endif

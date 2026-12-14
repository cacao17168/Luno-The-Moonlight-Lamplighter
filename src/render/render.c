#include "render.h"
#include "../platform/platform.h"

static renderer_t *local_r;

int render_init(renderer_t *r) {
    if(!r) return 1;
    local_r = r;
    return 0;
}

void render_begin() {
    if(!local_r) return;
    platform_renderer_begin(local_r);
}

void render_end() {
    if(!local_r) return;
    platform_renderer_end(local_r);
}

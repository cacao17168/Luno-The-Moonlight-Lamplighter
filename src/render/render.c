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

int render_map(const map_t *m, const char *bg, const camera_t *cam) {
    if(!m || !cam || !local_r) return 1;

    rect_t src = {
        cam->x,
        cam->y,
        cam->width,
        cam->height
    };
    rect_t dst = {
        0,
        0,
        cam->width,
        cam->height
    };
    texture_t *t = assets_get_texture(local_r, bg);
    if(!t) return 2;

    platform_draw_texture(local_r, t, &src, &dst);

    return 0;
}

#include "render.h"
#include "../platform/platform.h"
#include "../platform/logger.h"
#include <stdint.h>

static renderer_t *local_r;

int render_init(renderer_t *r) {
    if(!r) {
        LOG_ERR(LOG_CAT_RENDER, "Render initialization failed, got NULL renderer");
        return 1;
    }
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
    if(!t) {
        static uint64_t last_err_time = 0;
        uint64_t now = platform_get_ticks_ms(); // this is workaround, will fix one day
        if(now - last_err_time >= 3000) {
            LOG_ERR(LOG_CAT_RENDER, "Background texture not found: %s", bg);
            last_err_time = now;
        }
        return 2;
    }

    platform_draw_texture(local_r, t, &src, &dst);

    return 0;
}

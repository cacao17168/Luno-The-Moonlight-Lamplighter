#include "src/platform/logger.h"
#include "src/platform/platform.h"
#include "src/assets/assets.h"
#include "src/input/input.h"
#include "src/camera/camera.h"
#include "src/render/render.h"

int main(void) {
    log_init(LOG_LEVEL_DEBUG);
    LOG_INFO(LOG_CAT_CORE, "Starting luno...");

    app_t *app;
    app = app_create("Luno", 1280, 720, 640, 360);

    assets_init();

    camera_t camera;
    camera_init(&camera, 640, 360);

    map_t map;

    kb_key_t keyboard[KEY_COUNT];
    render_init(app_renderer(app));

    char *bg = "assets/stages/01_extinguished_trails.png";
    texture_t *t = platform_load_texture(app_renderer(app), bg);
    assets_put(bg, t);

    while(app_running(app)) {
        platform_pump_events();
        app_poll_quit(app);
        time_tick(app_game_time(app));
        get_keys(keyboard);
        render_begin();
        render_map(&map, bg, &camera);
        render_end();
    }

    LOG_INFO(LOG_CAT_CORE, "Shutdown");
    app_destroy(app);
    log_shutdown();
    return 0;
}

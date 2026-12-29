#ifndef PLATFORM_H_
#define PLATFORM_H_

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct renderer_s renderer_t;
typedef struct window_s window_t;
typedef struct color_s color_t;
typedef struct font_s font_t;
typedef struct game_time_s game_time_t;
typedef struct app_s app_t;
typedef struct texture_s texture_t;

typedef struct config_doc_s config_doc_t;
typedef struct config_node_s config_node_t;

typedef struct {
    int x;
    int y;
    int w;
    int h;
} rect_t;

typedef enum {
    KEY_W,
    KEY_A,
    KEY_S,
    KEY_D,
    KEY_SPACE,
    KEY_F11,
    KEY_ESC,
    KEY_MOUSE_LMB,
    KEY_COUNT
} kb_key_t;

app_t *app_create(const char *title, int w, int h, int log_w, int log_h);
int app_init(app_t *app, const char *title, int w, int h, int log_w, int log_h);
void app_destroy(app_t *app);
int app_shutdown(app_t *app);
int app_poll_quit(app_t *app);
renderer_t *app_renderer(app_t *a);
int app_running(app_t *a);

game_time_t *app_game_time(app_t *a);
float time_tick(game_time_t *time);
uint64_t platform_get_ticks_ms();

int platform_renderer_begin(renderer_t *r);
int platform_renderer_end(renderer_t *r);

texture_t* platform_load_texture(renderer_t *r, const char *path);
void platform_free_texture(texture_t *t);
int platform_draw_texture(renderer_t *r, texture_t *t, rect_t *src, rect_t *dst);

font_t *platform_load_ttf(char *filename);
void platform_free_ttf(font_t *f);
texture_t *platform_render_blended(renderer_t *r, font_t *f, const char *text, color_t *col);
const char *platform_get_ttf_path(font_t *f);
color_t platform_color(uint8_t r, uint8_t g, uint8_t b, uint8_t a);

config_doc_t *config_load_file(const char *filename);
void config_free(config_doc_t *doc);
config_node_t *config_get_root(config_doc_t *doc);
config_node_t *config_get_node(config_node_t *obj, const char *key);
const char *config_get_str(config_node_t *obj, const char *key, const char *def_val);
int64_t config_get_int(config_node_t *obj, const char *key, int64_t def_val);
double config_get_float(config_node_t *obj, const char *key, double def_val);
bool config_get_bool(config_node_t *obj, const char *key, bool def_val);
size_t config_array_size(config_node_t *arr);
config_node_t *config_array_get(config_node_t *arr, size_t idx);

void platform_pump_events();
kb_key_t *platform_keyboard_state(int *nk);

#endif

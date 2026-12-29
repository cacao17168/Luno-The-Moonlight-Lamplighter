#include "platform.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_error.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_keyboard.h>
#include <SDL2/SDL_mouse.h>
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_surface.h>
#include <SDL2/SDL_timer.h>
#include <SDL2/SDL_video.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdlib.h>

#include "logger.h"
#include "../utils/memory.h"
#include "../utils/string.h"

#define YYJSON_DISABLE_WRITER            1
#define YYJSON_DISABLE_MUTABLE           1
#define YYJSON_DISABLE_UTILS             1
#define YYJSON_DISABLE_UTF8_VALIDATION   1

#include "../../third_party/yyjson/yyjson.h"

typedef struct renderer_s {
    SDL_Renderer *sdl;
    SDL_Window *window_link;
    int logic_h;
    int logic_w;
} renderer_t;

typedef struct window_s {
    SDL_Window *sdl_wnd;
    int height;
    int width;
    const char *title;
} window_t;

typedef struct color_s {
    Uint8 r;
    Uint8 g;
    Uint8 b;
    Uint8 a;
} color_t;

typedef struct font_s {
    TTF_Font* font;
    const char *ttf_file;
} font_t;

typedef struct game_time_s {
    Uint64 prev_ticks;
    Uint64 cur_ticks;
    Uint64 freq;
    double total_pass;
} game_time_t;

typedef struct app_s {
    window_t window;
    renderer_t renderer;
    game_time_t time;
    font_t main_font;
    int running; //1 when running and 0 when not running
} app_t;

typedef struct texture_s {
    const char *path;
    SDL_Surface *surf;
    SDL_Texture *texture;
} texture_t;

app_t *app_create(const char *title, int w, int h, int log_w, int log_h) {
    if(!title) {
        LOG_ERR(LOG_CAT_CORE, "Got title NULL pointer");
        exit(EXIT_FAILURE);
    };

    app_t *a = xcalloc(1, sizeof(app_t));
    if(!a) {
        LOG_FATAL(LOG_CAT_CORE, "Failed to allocate app memory");
        abort();
    };
    if(app_init(a, title, w, h, log_w, log_h) != 0) {
        exit(EXIT_FAILURE);
    }
    LOG_INFO(LOG_CAT_CORE, "App created: %s, %dx%d", title, w, h);
    return a;
}

int app_init(app_t *app, const char *title, int w, int h, int log_w, int log_h) {
    if(!app || !title) return 1;

    if(SDL_Init(SDL_INIT_VIDEO) < 0) {
        LOG_FATAL(LOG_CAT_CORE, "Failed to initialize SDL: %s", SDL_GetError());
        abort();
    }
    if(IMG_Init(IMG_INIT_PNG) <= 0) {
        LOG_FATAL(LOG_CAT_CORE, "Failed to initialize SDL Image: %s", IMG_GetError());
        abort();
    }
    if(TTF_Init() < 0) {
        LOG_FATAL(LOG_CAT_CORE, "Failed to initialize SDL TTF: %s", TTF_GetError());
        abort();
    }

    app->running = 1;

    app->window.height = h;
    app->window.width = w;
    app->window.title = title;
    app->window.sdl_wnd = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, w, h, SDL_WINDOW_SHOWN);
    if(app->window.sdl_wnd == NULL) {
        LOG_FATAL(LOG_CAT_CORE, "Failed to create window: %s", SDL_GetError());
        abort();
    }

    app->renderer.window_link = app->window.sdl_wnd;
    app->renderer.logic_w = log_w;
    app->renderer.logic_h = log_h;
    app->renderer.sdl = SDL_CreateRenderer(app->renderer.window_link, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if(app->renderer.sdl == NULL) {
        LOG_FATAL(LOG_CAT_CORE, "Failed to initialize SDL renderer: %s", SDL_GetError());
        abort();
    }

    app->time.prev_ticks = SDL_GetPerformanceCounter();
    app->time.cur_ticks = app->time.prev_ticks;
    app->time.freq = SDL_GetPerformanceFrequency();

    if(SDL_RenderSetLogicalSize(app->renderer.sdl, log_w, log_h) < 0) {
        LOG_FATAL(LOG_CAT_CORE, "Failed to set logical width - %d, height - %d: %s", log_w, log_h, SDL_GetError());
        abort();
    }
    return 0;
}

int app_shutdown(app_t *app) {
    if(!app) return 1;

    LOG_INFO(LOG_CAT_CORE, "Shutdown the app: %s", app->window.title);
    SDL_DestroyRenderer(app->renderer.sdl);
    SDL_DestroyWindow(app->window.sdl_wnd);
    SDL_Quit();
    IMG_Quit();
    TTF_Quit();
    return 0;
}

void app_destroy(app_t *app) {
    if(app) {
        app_shutdown(app);
        free(app);
    }
}

int app_poll_quit(app_t *app) {
    SDL_Event e;
    if(SDL_PeepEvents(&e, 1, SDL_GETEVENT, SDL_QUIT, SDL_QUIT) > 0) {
        app->running = 0;
        return 1;
    }
    return 0;
}

renderer_t *app_renderer(app_t *a) {
    return a ? &a->renderer : NULL;
}

int app_running(app_t *a) {
    return a ? a->running : 0;
}

color_t platform_color(uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    color_t c = {r, g, b, a};
    return c;
}

float time_tick(game_time_t *time) {
    if(!time) return -1;

    time->prev_ticks = time->cur_ticks;
    time->cur_ticks = SDL_GetPerformanceCounter();

    time->total_pass += (double)(time->cur_ticks - time->prev_ticks) / time->freq;
    return (float)(time->cur_ticks - time->prev_ticks) / time->freq;
}

uint64_t platform_get_ticks_ms() {
    return SDL_GetTicks64();
}

game_time_t *app_game_time(app_t *a) {
    return a ? &a->time : NULL;
}

int platform_renderer_begin(renderer_t *r) {
    if(!r) return 1;

    SDL_RenderClear(r->sdl);
    return 0;
}

int platform_renderer_end(renderer_t *r) {
    if(!r) return 1;

    SDL_RenderPresent(r->sdl);
    return 0;
}

texture_t* platform_load_texture(renderer_t *r, const char *path) {
    if(!r || !path) {
        LOG_ERR(LOG_CAT_PLATFORM, "Got NULL on enter platform_load_texture()");
        return NULL;
    }

    SDL_Surface *surf = IMG_Load(path);
    if(!surf) {
        LOG_ERR(LOG_CAT_PLATFORM, "Got NULL while loading image[%s]: %s", path, SDL_GetError());
        return NULL;
    }

    SDL_Texture *tex = SDL_CreateTextureFromSurface(r->sdl, surf);
    SDL_FreeSurface(surf);
    if(!tex) {
        LOG_ERR(LOG_CAT_PLATFORM, "Got NULL while processing surfing to texture %s", SDL_GetError());
        return NULL;
    }

    texture_t *t = xmalloc(sizeof(texture_t));
    if(!t) {
        SDL_DestroyTexture(tex);
        LOG_ERR(LOG_CAT_PLATFORM, "Got OOM while allocating texture mem");
        return NULL;
    }

    t->path = xstrdup(path);
    t->surf = NULL;
    t->texture = tex;
    LOG_INFO(LOG_CAT_PLATFORM, "Successfully loaded texture: %s", path);
    return t;
}

void platform_free_texture(texture_t *t) {
    if(!t) {
        LOG_ERR(LOG_CAT_PLATFORM, "Got NULL on enter platform_free_texture()");
        return;
    };
    if(t->texture) SDL_DestroyTexture(t->texture);
    LOG_INFO(LOG_CAT_PLATFORM, "Successfully freed up texture: %s", t->path);
    //free(t->path);
    free(t);
}

int platform_draw_texture(renderer_t *r, texture_t *t, rect_t *src, rect_t *dst) {
    if(!t) return 1;
    if(!t->texture) return 2;

    int status = SDL_RenderCopy(r->sdl, t->texture, (SDL_Rect *)src, (SDL_Rect *)dst);
    if(status < 0) return 3;

    return 0;
}

font_t *platform_load_ttf(char *filename) {
    if(!filename) {
        LOG_ERR(LOG_CAT_PLATFORM, "Got NULL on enter platform_load_ttf()");
        return NULL;
    }

    TTF_Font* ttf_font = TTF_OpenFont(filename, 8);
    if(!ttf_font) {
        LOG_ERR(LOG_CAT_PLATFORM, "Got NULL while opening ttf[%s]: %s", filename, SDL_GetError());
        return NULL;
    }

    font_t *font = xmalloc(sizeof(font_t));
    font->font = ttf_font;
    font->ttf_file = filename;
    LOG_INFO(LOG_CAT_PLATFORM, "Successfully loaded font: %s", filename);
    return font;
}

void platform_free_ttf(font_t *f) {
    if(!f) {
        LOG_ERR(LOG_CAT_PLATFORM, "Got NULL on enter platform_free_ttf()");
        return;
    }
    TTF_CloseFont(f->font);
    LOG_INFO(LOG_CAT_PLATFORM, "Successfully freed up font: %s", f->ttf_file);
    free(f);
    f = NULL;
}

texture_t *platform_render_blended(renderer_t *r, font_t *f, const char *text, color_t *col) {
    if(!f || !text || !col) return NULL;
    SDL_Surface *s = TTF_RenderUTF8_Blended(f->font, text, *(SDL_Color *)col);
    if(!s) return NULL;
    SDL_Texture *t = SDL_CreateTextureFromSurface(r->sdl, s);
    SDL_FreeSurface(s);
    if(!t) return NULL;
    texture_t *out = xmalloc(sizeof(texture_t));
    if(!out) return NULL;
    out->texture = t;
    out->surf = NULL;
    out->path = NULL;
    return out;
}

const char *platform_get_ttf_path(font_t *f) {
    if(!f) return NULL;

    return f->ttf_file;
}

config_doc_t *config_load_file(const char *filename) {
    yyjson_read_flag flg = YYJSON_READ_ALLOW_COMMENTS | YYJSON_READ_ALLOW_TRAILING_COMMAS;
    yyjson_doc *doc = yyjson_read_file(filename, flg, NULL, NULL);
    return (config_doc_t *)doc;
}

void config_free(config_doc_t *doc) {
    if(doc) {
        yyjson_doc_free((yyjson_doc *)doc);
    }
}

config_node_t *config_get_root(config_doc_t *doc) {
    if(!doc) return NULL;
    return (config_node_t *)yyjson_doc_get_root((yyjson_doc *)doc);
}

config_node_t *config_get_node(config_node_t *obj, const char *key) {
    if(!obj || !key) return NULL;
    return (config_node_t *)yyjson_obj_get((yyjson_val *)obj, key);
}

const char *config_get_str(config_node_t *obj, const char *key, const char *def_val) {
    if(!obj || !key || !def_val) return NULL;
    yyjson_val *val = yyjson_obj_get((yyjson_val *)obj, key);
    return yyjson_is_str(val) ? yyjson_get_str(val) : def_val;
}

int64_t config_get_int(config_node_t *obj, const char *key, int64_t def_val) {
    if(!obj || !key) return def_val;
    yyjson_val *val = yyjson_obj_get((yyjson_val *)obj, key);
    return yyjson_is_int(val) ? yyjson_get_int(val) : def_val;
}

double config_get_float(config_node_t *obj, const char *key, double def_val) {
    if(!obj || !key) return def_val;
    yyjson_val *val = yyjson_obj_get((yyjson_val *)obj, key);
    return yyjson_is_num(val) ? yyjson_get_num(val) : def_val;
}

bool config_get_bool(config_node_t *obj, const char *key, bool def_val) {
    if(!obj || !key) return def_val;
    yyjson_val *val = yyjson_obj_get((yyjson_val *)obj, key);
    return yyjson_is_bool(val) ? yyjson_get_bool(val) : def_val;
}

size_t config_array_size(config_node_t *arr) {
    if(!arr) return 0;
    return yyjson_is_arr((yyjson_val *)arr) ? yyjson_arr_size((yyjson_val *)arr) : 0;
}

config_node_t *config_array_get(config_node_t *arr, size_t idx) {
    if(!yyjson_is_arr((yyjson_val *)arr)) return NULL;
    return (config_node_t *)yyjson_arr_get((yyjson_val *)arr, idx);
}

void platform_pump_events() {
    SDL_PumpEvents();
}

kb_key_t *platform_keyboard_state(int *nk) {
    static kb_key_t keys[KEY_COUNT] = {0};

    const Uint8 *sdl_state = SDL_GetKeyboardState(NULL);
    if(!sdl_state) {
        if(nk) *nk = 0;
        return keys;
    }

    keys[KEY_W] = sdl_state[SDL_SCANCODE_W];
    keys[KEY_A] = sdl_state[SDL_SCANCODE_A];
    keys[KEY_S] = sdl_state[SDL_SCANCODE_S];
    keys[KEY_D] = sdl_state[SDL_SCANCODE_D];
    keys[KEY_SPACE] = sdl_state[SDL_SCANCODE_SPACE];
    keys[KEY_F11] = sdl_state[SDL_SCANCODE_F11];
    keys[KEY_ESC] = sdl_state[SDL_SCANCODE_ESCAPE];

    Uint32 mouse = SDL_GetMouseState(NULL, NULL);
    keys[KEY_MOUSE_LMB] = (mouse & SDL_BUTTON_LMASK) != 0;

    if(nk) {
        *nk = KEY_COUNT;
    }

    return keys;
}

#include "logger.h"
#include <SDL2/SDL_log.h>
#include <stdio.h>
#include <time.h>

#define COLOR_RESET   "\033[0m"
#define COLOR_GRAY    "\033[90m"
#define COLOR_CYAN    "\033[36m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_RED     "\033[31m"
#define COLOR_MAGENTA "\033[35m"

static const char *cat_names[] = {
    "ASSETS", "PHYSICS", "ENTITY", "INPUT", "ANIM", "MAP", "PLATFORM", "CORE", "RENDER", "TRIGGER", "CONFIG"
};

static SDL_LogPriority to_sdl_priority(log_level_t level) {
    switch(level) {
        case LOG_LEVEL_TRACE: return SDL_LOG_PRIORITY_VERBOSE;
        case LOG_LEVEL_DEBUG: return SDL_LOG_PRIORITY_DEBUG;
        case LOG_LEVEL_INFO:  return SDL_LOG_PRIORITY_INFO;
        case LOG_LEVEL_WARN:  return SDL_LOG_PRIORITY_WARN;
        case LOG_LEVEL_ERR:   return SDL_LOG_PRIORITY_ERROR;
        case LOG_LEVEL_FATAL: return SDL_LOG_PRIORITY_CRITICAL;
        default:              return SDL_LOG_PRIORITY_INFO;
    }
}

static void sdl_log_callback(void *userdata, int category, SDL_LogPriority priority, const char *message) {
    if(!message) return;
    (void)userdata;

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    char time_buf[16];
    strftime(time_buf, sizeof(time_buf), "%H:%M:%S", t);

    const char *color = COLOR_RESET;
    const char *level_str = "INFO";

    switch (priority) {
        case SDL_LOG_PRIORITY_VERBOSE:  color = COLOR_GRAY;    level_str = "TRACE"; break;
        case SDL_LOG_PRIORITY_DEBUG:    color = COLOR_CYAN;    level_str = "DEBUG"; break;
        case SDL_LOG_PRIORITY_INFO:     color = COLOR_GREEN;   level_str = "INFO "; break;
        case SDL_LOG_PRIORITY_WARN:     color = COLOR_YELLOW;  level_str = "WARN "; break;
        case SDL_LOG_PRIORITY_ERROR:    color = COLOR_RED;     level_str = "ERROR"; break;
        case SDL_LOG_PRIORITY_CRITICAL: color = COLOR_MAGENTA; level_str = "FATAL"; break;
        default: break;
    }

    const char *cat_str = "SDL";
    if(category >= SDL_LOG_CATEGORY_CUSTOM) {
        int idx = category - SDL_LOG_CATEGORY_CUSTOM;
        if(idx >= 0 && idx < (int)(sizeof(cat_names) / sizeof(cat_names[0]))) {
            cat_str = cat_names[idx];
        }
    }

    FILE *out = (priority >= SDL_LOG_PRIORITY_ERROR) ? stderr : stdout;

    fprintf(out, "%s[%s]%s %s[%s]%s [%s] %s\n", COLOR_GRAY, time_buf, COLOR_RESET, color, level_str, COLOR_RESET, cat_str, message);
}

void log_init(log_level_t min) {
    SDL_LogSetOutputFunction(sdl_log_callback, NULL);
    SDL_LogSetAllPriority(to_sdl_priority(min));
}

void log_shutdown() {
    SDL_LogSetOutputFunction(NULL, NULL);
}

void log_message(log_level_t level, log_category_t cat, const char *file, int line, const char *fmt, ...) {
    char msg_buf[1024];

    va_list args;
    va_start(args, fmt);
    vsnprintf(msg_buf, sizeof(msg_buf), fmt, args);
    va_end(args);

    int sdl_cat = SDL_LOG_CATEGORY_CUSTOM + (int)cat;
    SDL_LogPriority sdl_prio = to_sdl_priority(level);

#ifdef NDEBUG
    SDL_LogMessage(sdl_cat, sdl_prio, "%s", msg_buf);
#else
    const char *short_file = strrchr(file, '/');
    short_file = short_file ? short_file + 1 : file;

    SDL_LogMessage(sdl_cat, sdl_prio, "%s (%s:%d)", msg_buf, short_file, line);
#endif
}

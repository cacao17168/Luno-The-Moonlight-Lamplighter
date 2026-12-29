#ifndef LOGGER_H
#define LOGGER_H

typedef enum {
    LOG_LEVEL_TRACE,
    LOG_LEVEL_DEBUG,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARN,
    LOG_LEVEL_ERR,
    LOG_LEVEL_FATAL
} log_level_t;

typedef enum {
    LOG_CAT_ASSETS,
    LOG_CAT_PHYSICS,
    LOG_CAT_ENTITY,
    LOG_CAT_INPUT,
    LOG_CAT_ANIM,
    LOG_CAT_MAP,
    LOG_CAT_PLATFORM,
    LOG_CAT_CORE,
    LOG_CAT_RENDER,
    LOG_CAT_TRIGGER,
    LOG_CAT_CONFIG
} log_category_t;

void log_init(log_level_t min);
void log_shutdown();

void log_message(log_level_t level, log_category_t cat, const char *file, int line, const char *fmt, ...);

#define LOG_INFO(cat, ...)   log_message(LOG_LEVEL_INFO,  cat, __FILE__, __LINE__, __VA_ARGS__)
#define LOG_WARN(cat, ...)   log_message(LOG_LEVEL_WARN,  cat, __FILE__, __LINE__, __VA_ARGS__)
#define LOG_ERR(cat, ...)    log_message(LOG_LEVEL_ERR,   cat, __FILE__, __LINE__, __VA_ARGS__)
#define LOG_FATAL(cat, ...)  log_message(LOG_LEVEL_FATAL, cat, __FILE__, __LINE__, __VA_ARGS__)

#ifdef NDEBUG
    #define LOG_TRACE(cat, ...) ((void)0)
    #define LOG_DEBUG(cat, ...) ((void)0)
#else
    #define LOG_TRACE(cat, ...) log_message(LOG_LEVEL_TRACE, cat, __FILE__, __LINE__, __VA_ARGS__)
    #define LOG_DEBUG(cat, ...) log_message(LOG_LEVEL_DEBUG, cat, __FILE__, __LINE__, __VA_ARGS__)
#endif

#endif

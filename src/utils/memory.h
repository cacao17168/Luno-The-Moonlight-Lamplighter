#ifndef MEMORY_UTIL_H_
#define MEMORY_UTIL_H_

#include <stddef.h>

void *xmalloc_impl(size_t size, const char *file, int line);

void *xrealloc_impl(void *ptr, size_t size, const char *file, int line);

void *xcalloc_impl(size_t count, size_t size, const char *file, int line);

#define xmalloc(size) xmalloc_impl((size), __FILE__, __LINE__)

#define xrealloc(size) xrealloc_impl((size), __FILE__, __LINE__)

#define xcalloc(size) xcalloc_impl((size), __FILE__, __LINE__)

#endif

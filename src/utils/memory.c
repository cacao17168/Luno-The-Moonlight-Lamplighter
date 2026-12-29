#include "memory.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void *xmalloc_impl(size_t size, const char *file, int line) {
    void *ptr = malloc(size ? size : 1);
    if(!ptr) {
        fprintf(stderr, "fatal: %s:%d: xmalloc(%zu) failed: %s\n", file, line, size, strerror(errno));
        exit(EXIT_FAILURE);
    }
    return ptr;
}

void *xrealloc_impl(void *ptr, size_t size, const char *file, int line) {
    void *new_ptr = realloc(ptr, size ? size : 1);
    if(!new_ptr) {
        fprintf(stderr, "fatal: %s:%d: xrealloc(%zu) failed: %s", file, line, size, strerror(errno));
        exit(EXIT_FAILURE);
    }
    return new_ptr;
}

void *xcalloc_impl(size_t count, size_t size, const char *file, int line) {
    size_t ccount = count ? count : 1;
    size_t ssize = size ? size : 1;
    void *ptr = calloc(ccount, ssize);
    if(!ptr) {
        fprintf(stderr, "fatal: %s:%d: xcalloc(%zu, %zu) failed: %s", file, line, count, size, strerror(errno));
        exit(EXIT_FAILURE);
    }
    return ptr;
}

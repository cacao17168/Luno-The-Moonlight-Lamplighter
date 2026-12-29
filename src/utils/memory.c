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

#include "string.h"
#include "memory.h"
#include <string.h>
#include <stdlib.h>

char *xstrdup(const char *src) {
    size_t len = strlen(src) + 1;
    char *new_str = xmalloc(len);
    return memcpy(new_str, src, len);
}

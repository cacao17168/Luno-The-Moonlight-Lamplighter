#include "input.h"
#include "../platform/platform.h"
#include <string.h>

int get_keys(kb_key_t *keys) {
    if(!keys) return 1;

    int count = 0;
    const kb_key_t *state = platform_keyboard_state(&count);
    memcpy(keys, state, count * sizeof(kb_key_t));
    return 0;
}

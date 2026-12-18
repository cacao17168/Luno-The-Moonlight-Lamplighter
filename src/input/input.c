#include "input.h"
#include "../platform/platform.h"

int get_keys(kb_key_t *keys) {
    if(!keys) return 1;

    platform_pump_events();
    keys = platform_keyboard_state(NULL);
    return 0;
}

#include "animation.h"
#include "../platform/logger.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

anim_clip_t *anim_cfg_load(const char *filename) {
    if(!filename) return NULL;
    FILE *f = fopen(filename, "r");
    if(!f) {
        return NULL;
    }

    anim_clip_t *clips = NULL;
    size_t count = 0;

    //TODO
}

void anim_play(anim_state_t *a, const anim_clip_t *clip) {
    if(!a || !clip) return;
    if(a->clip == clip) return;

    a->clip = clip;
    a->current_frame = 0;
    a->timer = 0;
    a->finished = 0;
}

void anim_update(anim_state_t *a, float dt) {
    if(!a || a->finished || !a->clip) {
        LOG_ERR(LOG_CAT_ANIM, "Anim is finished or got NULL on enter");
        return;
    }
    if(a->clip->frame_count <= 1) {
        if(!a->clip->loop) a->finished = 1;
        return;
    }

    a->timer += dt;

    while(a->timer >= a->clip->frame_time) {
        a->timer -= a->clip->frame_time;
        a->current_frame++;

        if(a->current_frame >= a->clip->frame_count) {
            if(a->clip->loop) {
                a->current_frame = 0;
            } else {
                a->current_frame = a->clip->frame_count - 1;
                a->finished = 1;
                break;
            }
        }
    }
}

int anim_cur_frame(const anim_state_t *a) {
    if(!a) return -1;
    return a->current_frame;
}

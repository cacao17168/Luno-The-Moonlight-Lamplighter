#include "entity.h"
#include <string.h>
#include <math.h>
#include "../platform/logger.h"

#define PLAYER_ACCEL 1800.0f
#define PLAYER_MAX_SPEED 230.0f
#define PLAYER_FRICTION 1600.0f
#define PLAYER_JUMP_VEL -540.0f
#define PLAYER_GRAVITY 1500.0f
#define PLAYER_MAX_FALL 900.0f

#define PLAYER_FIRE_CD 0.18f
#define PLAYER_TOUCH_CD 0.75f
#define PLAYER_REGEN_CD 1.0f
#define PLAYER_SHOT_SPEED 520.0f
#define PLAYER_MAX_HEALTH 6

#define ENEMY_SPEED 110.0f
#define ENEMY_GRAVITY 1500.0f
#define ENEMY_MAX_FALL 900.0f
#define ENEMY_FIRE_CD 1.0f
#define ENEMY_TOUCH_CD 0.75f
#define ENEMY_SHOT_SPEED 380.0f
#define ENEMY_AGGRO_RANGE 280.0f

#define PROJECTILE_SPEED 520.0f

static const anim_clip_t clip;

static int rect_hits_solid(map_t *m, float x, float y, int w, int h) {
    if(!m) return -1;
    (void)w;
    (void)h;

    if(map_is_solid(m, x, y) == TILE_SOLID) return 1;

    return 0;
}

static void resolve_x(entity_t *e, map_t *m) {
    if(!e || !m) return;

    int ts = m->tile_size;
    float x = e->x;
    float y = e->y;

    int gx0 = (int)floorf(x / ts);
    int gx1 = (int)floorf((x + e->w - 1) / ts);
    int gy0 = (int)floorf(y / ts);
    int gy1 = (int)floorf((y + e->h - 1) / ts);

    for(int gy = gy0; gy <= gy1; gy++) {
        for(int gx = gx0; gx <= gx1; gx++) {
            if(map_get_tile(m, gx, gy) != TILE_SOLID) continue;
            if(e->vx > 0.0f) e->x = (float)(gx * ts) - (float)e->w;
            else e->x = (float)(gx + 1) * ts;
            e->vx = 0.0f;
            return;
        }
    }
}

static void resolve_y(entity_t *e, map_t *m, float prev_bottom) {
    if(!e || !m) return;

    int ts = m->tile_size;
    float x = e->x;
    float y = e->y;

    int gx0 = (int)floorf(x / ts);
    int gx1 = (int)floorf((x + e->w - 1) / ts);
    int gy0 = (int)floorf(y / ts);
    int gy1 = (int)floorf((y + e->h - 1) / ts);

    for(int gy = gy0; gy <= gy1; gy++) {
        for(int gx = gx0; gx <= gx1; gx++) {
            tile_type t = map_get_tile(m, gx, gy);
            int solid = (t == TILE_SOLID);
            int platform = (t == TILE_PLATFORM);
            if(!solid && !platform) {
                e->on_ground = 0;
                continue;
            }

            if(e->vy > 0.0f) {
                if(platform) {
                    float top = (float)(gy * ts);
                    if(prev_bottom > top + 0.5f) continue;
                }
                e->y = (float)(gy * ts) - (float)e->h;
                e->vy = 0.0f;
                e->on_ground = 1;
                return;
            } else if(e->vy < 0.0f && solid) {
                e->y = (float)((gy + 1) * ts);
                e->vy = 0.0f;
                return;
            }
        }
    }
}

static int platform_below(map_t *m, float gx, float gy) {
    if(!m) return -1;
    tile_type t = map_get_tile(m, gx, gy);
    return (t == TILE_PLATFORM);
}

static int aabb_hit(float ax, float ay, int aw, int ah,
                    float bx, float by, int bw, int bh) {
    return ax < bx + (float)bw && ax + (float)aw > bx &&
           ay < by + (float)bh && ay + (float)ah > by;
}

static void player_update(entity_t *self, world_t *w, float dt) {
    if(!self || !w || dt <= 0.0f) return;
    if(!self->alive) return;

    const kb_key_t *in = w->input;
    int left = in[KEY_A];
    int right = in[KEY_D];
    int jump = in[KEY_SPACE];
    int shoot = in[KEY_MOUSE_LMB];

    int dir = right - left;
    if(dir != 0) self->facing = dir;
    if(dir != 0) {
        self->vx += self->facing * PLAYER_ACCEL * dt;
        if(self->vx > PLAYER_MAX_SPEED) self->vx = PLAYER_MAX_SPEED;
        if(self->vx < -PLAYER_MAX_SPEED) self->vx = -PLAYER_MAX_SPEED;
    } else {
        float fr = PLAYER_FRICTION * dt;
        if(self->vx > 0.0f) {
            self->vx -= fr;
            if(self->vx < 0.0f) self->vx = 0.0f;
        } else if (self->vx < 0.0f) {
            self->vx += fr;
            if(self->vx > 0.0f) self->vx = 0.0f;
        }
    }

    if(!self->on_ground) {
        self->vy += PLAYER_GRAVITY * dt;
        if(self->vy > PLAYER_MAX_FALL) self->vy = PLAYER_MAX_FALL;
    }

    if(jump & self->on_ground) {
        self->vy = PLAYER_JUMP_VEL;
        self->on_ground = 0;
    }

    self->x += self->vx * dt;
    resolve_x(self, w->map);

    float prev_bottom = self->y + (float)self->h;
    self->y += self->vy * dt;
    resolve_y(self, w->map, prev_bottom);

    if(self->touch_cooldown > 0.0f) {
        self->touch_cooldown -= dt;
        if(self->touch_cooldown < 0.0f) self->touch_cooldown = 0.0f;
    }
    if(self->fire_cooldown > 0.0f) {
        self->fire_cooldown -= dt;
        if(self->fire_cooldown < 0.0f) self->fire_cooldown = 0.0f;
    }
    if(self->regen_cooldown > 0.0f) {
        self->regen_cooldown -= dt;
        if(self->regen_cooldown < 0.0f) self->regen_cooldown = 0.0f;
    } else if(self->health < PLAYER_MAX_HEALTH && self->touch_cooldown <= 0.0f) {
        self->health += 1;
        self->regen_cooldown = PLAYER_REGEN_CD;
    }

    if(shoot && self->fire_cooldown <= 0.0f) {
        float muzzle_x = self->x + self->w * 0.5f + (float)self->facing * (self->w * 0.5f + 4.0f);
        float muzzle_y = self->y + self->h * 0.4f;
        spawn_projectile(w, muzzle_x, muzzle_y, (float)self->facing * PLAYER_SHOT_SPEED, 0.0f, self->team, self->damage);
        self->fire_cooldown = PLAYER_FIRE_CD;
    }
}

static void player_on_touch(entity_t *self, entity_t *other, world_t *w) {
    (void)w;
    if(!self || !other) return;
    if(!self->alive || !other->alive) return;

    if(other->team == self->team) return;

    if(self->touch_cooldown > 0.0f) return;

    if(other->damage > 0) {
        self->health -= other->damage;
        self->touch_cooldown = PLAYER_TOUCH_CD;
    }

    if(self->health <= 0) {
        self->health = 0;
        self->alive = 0;
    }
    LOG_DEBUG(LOG_CAT_ENTITY, "Player_on_touch: alive - %d, touch_cooldown - %f, health - %d, got damage - %d", self->alive, self->touch_cooldown, self->health, other->damage);
}

static void enemy_update(entity_t *self, world_t *w, float dt) {
    if(!self || !w || dt < 0.0f) return;
    if(!self->alive) return;

    if(self->touch_cooldown > 0.0f) {
        self->touch_cooldown -= dt;
        if(self->touch_cooldown < 0.0f) self->touch_cooldown = 0.0f;
    }
    if(self->fire_cooldown > 0.0f) {
        self->fire_cooldown -= dt;
        if(self->fire_cooldown < 0.0f) self->fire_cooldown = 0.0f;
    }

    self->vx = (float)self->facing * ENEMY_SPEED;
    self->vy += ENEMY_GRAVITY * dt;
    if(self->vy > ENEMY_MAX_FALL) self->vy = ENEMY_MAX_FALL;

    float vx_before = self->vx;
    self->x += self->vx * dt;
    resolve_x(self, w->map);
    if(vx_before != 0.0f && self->vx == 0.0f) {
        self->facing = -self->facing;
    }

    if(self->on_ground) {
        float probe_x = self->x + (self->facing > 0 ? (float)self->w : -1.0f);
        float probe_y = self->y + (float)self->h;
        int has_ground = rect_hits_solid(w->map, probe_x, probe_y, 1, 1) || platform_below(w->map, probe_x, probe_y);
        if(!has_ground) self->facing = -self->facing;
    }

    float prev_bottom = self->y + (float)self->h;
    self->y += self->vy * dt;
    resolve_y(self, w->map, prev_bottom);

    if(self->fire_cooldown <= 0.0f) {
        entity_t *p = world_player(w);
        if(p && p->alive) {
            float dx = p->x - self->x;
            float dy = p->y - self->y;
            if(fabsf(dx) < ENEMY_AGGRO_RANGE && fabsf(dy) < 80.0f) {
                self->facing = (dx > 0.0f) ? 1 : -1;
                float mx = self->x + self->w * 0.5f + (float)self->facing * (self->w * 0.5f + 4.0f);
                float my = self->y + self->h * 0.4f;
                spawn_projectile(w, mx, my, (float)self->facing * ENEMY_SHOT_SPEED, 0.0f, self->team, self->damage);
                self->fire_cooldown = ENEMY_FIRE_CD;
            }
        }
    }
}

static void enemy_on_touch(entity_t *self, entity_t *other, world_t *w) {
    (void)w;
    if(!self || !other) return;
    if(!self->alive || !other->alive) return;

    if(other->team == self->team) return;

    if(self->touch_cooldown > 0.0f) return;

    if(other->damage > 0 && other->type == ENTITY_PROJECTILE) {
        self->health -= other->damage;
        self->touch_cooldown = ENEMY_TOUCH_CD;
    }

    if(self->health <= 0) {
        self->health = 0;
        self->alive = 0;
    }
    LOG_DEBUG(LOG_CAT_ENTITY, "Enemy_on_touch: alive - %d, touch_cooldown - %f, health - %d, got damage - %d", self->alive, self->touch_cooldown, self->health, other->damage);
}

static void projectile_update(entity_t *self, world_t *w, float dt) {
    if(!self || !w || dt < 0.0f) return;
    if(!self->alive) return;

    self->lifetime -= dt;
    if(self->lifetime <= 0.0f) {
        self->alive = 0;
        return;
    }

    self->facing = (self->vx >= 0.0f) ? 1 : -1;

    self->x += self->vx * dt;

    self->y += self->vy * dt;

    if(w->map) {
        int cx = (int)floorf(self->x + self->w * 0.5f);
        int cy = (int)floorf(self->y + self->h * 0.5f);
        if(map_is_solid(w->map, cx, cy)) {
            self->alive = 0;
            return;
        }
        float wpx = floorf(w->map->width * w->map->tile_size);
        float hpx = floorf(w->map->height * w->map->tile_size);
        if(self->x < -64.0f || self->x > wpx + 64.0f || self->y < -64.0f || self->y > hpx + 64.0f) {
            self->alive = 0;
            return;
        }
    }
}

static void projectile_on_touch(entity_t *self, entity_t *other, world_t *w) {
    (void)w;
    if(!self || !other) return;
    if(!self->alive || !other->alive) return;

    if(other->team == self->team) return;

    self->health = 0;
    self->alive = 0;
}

void world_init(world_t *w) {
    memset(w, 0, sizeof(*w));
    w->count = 0;
    w->input = NULL;
    w->map = NULL; //need to be initialized in main.c now, fix in future
    LOG_INFO(LOG_CAT_PHYSICS, "World initialized successfully");
}

entity_t *world_player(world_t *w) {
    for(size_t i = 0; i < w->count; i++) {
        if(w->entities[i].type == ENTITY_PLAYER && w->entities[i].alive) {
            return &w->entities[i];
        }
    }
    return NULL;
}

entity_t *spawn_player(world_t *w, float x, float y) {
    if(!w) {
        LOG_ERR(LOG_CAT_ENTITY, "Can't spawn player, got NULL world");
        return NULL;
    }
    if(w->count >= MAX_ENTITIES) {
        LOG_WARN(LOG_CAT_ENTITY, "Max entity count was reached");
        return NULL;
    }

    entity_t *e = &w->entities[w->count++];
    memset(e, 0, sizeof(*e));

    e->type = ENTITY_PLAYER;
    e->alive = 1;
    e->x = x;
    e->y = y;
    e->vx = 0;
    e->vy = 0;
    e->w = 32;
    e->h = 32;
    e->health = PLAYER_MAX_HEALTH;
    e->damage = 2;
    e->team = 0;
    e->update = player_update;
    e->on_touch = player_on_touch;

    return e;
}

entity_t *spawn_enemy(world_t *w, float x, float y, int width, int height) {
    if(!w) {
        LOG_ERR(LOG_CAT_ENTITY, "Can't spawn enemy, got NULL world");
        return NULL;
    }
    if(w->count >= MAX_ENTITIES) {
        LOG_WARN(LOG_CAT_ENTITY, "Max entity count was reached");
        return NULL;
    }

    entity_t *e = &w->entities[w->count++];
    memset(e, 0, sizeof(*e));

    e->type = ENTITY_ENEMY;
    e->alive = 1;
    e->x = x;
    e->y = y;
    e->vx = 0;
    e->vy = 0;
    e->w = width;
    e->h = height;
    e->health = 8;
    e->damage = 2;
    e->team = 1;
    e->facing = -1;
    e->update = enemy_update;
    e->on_touch = enemy_on_touch;

    return e;
}

entity_t *spawn_projectile(world_t *w, float x, float y, float vx, float vy, int team, int damage) {
    if(!w) {
        LOG_ERR(LOG_CAT_ENTITY, "Can't spawn projectile, got NULL world");
        return NULL;
    }
    if(w->count >= MAX_ENTITIES) {
        LOG_WARN(LOG_CAT_ENTITY, "Max entity count was reached");
        return NULL;
    }

    entity_t *e = &w->entities[w->count++];
    memset(e, 0, sizeof(*e));

    e->type = ENTITY_PROJECTILE;
    e->alive = 1;
    e->x = x;
    e->y = y;
    e->w = 4;
    e->h = 4;
    e->vx = vx;
    e->vy = vy;
    e->damage = damage;
    e->team = team;
    e->lifetime = 3.0f;
    e->update = projectile_update;
    e->on_touch = projectile_on_touch;

    return e;
}

void world_update(world_t *w, kb_key_t *in, float dt) {
    if(!w || !in || dt < 0.0f) return;

    w->input = in;
    for(int i = 0; i < w->count; i++) {
        entity_t *e = &w->entities[i];
        if(!e->alive) continue;
        if(e->update) e->update(e, w, dt);
    }

    for(int i = 0; i < w->count; i++) {
        entity_t *a = &w->entities[i];
        if(!a->alive) continue;

        for(int j = i + 1; j < w->count; j++) {
            entity_t *b = &w->entities[j];
            if(!b->alive) continue;
            if(a->team == b->team) continue;

            if(!aabb_hit(a->x, a->y, a->w, a->h, b->x, b->y, b->w, b->h)) continue;

            if(a->type == ENTITY_PROJECTILE) {
                if(b->on_touch) b->on_touch(b, a, w);
                a->alive = 0;
            } else if(b->type == ENTITY_PROJECTILE) {
                if(a->on_touch) a->on_touch(a, b, w);
                b->alive = 0;
            } else {
                if(a->on_touch) a->on_touch(a, b, w);
                if(b->on_touch) b->on_touch(b, a, w);
            }
        }
    }

    int i = 0;
    while(i < w->count) {
        if(!w->entities[i].alive) {
            w->entities[i] = w->entities[w->count - 1];
            w->count--;
        } else {
            i++;
        }
    }
}

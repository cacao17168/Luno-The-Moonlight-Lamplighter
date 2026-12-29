#include "map.h"
#include <errno.h>
#include <stdlib.h>
#include "../utils/memory.h"
#include "../platform/logger.h"
#include <stdio.h>
#include <math.h>
#include <string.h>

map_t* map_load(const char *filename) {
    if(!filename) return NULL;

    FILE* f = fopen(filename, "r");
    if(!f) {
        LOG_ERR(LOG_CAT_MAP, "An error occured during map[%s] loading: %s", filename, strerror(errno));
        return NULL;
    }

    int id, w, h, ts;
    fscanf(f, "%d %d %d %d", &id, &w, &h, &ts);

    map_t* map = xmalloc(sizeof(map_t));
    map->id = id;
    map->width = w;
    map->height = h;
    map->tile_size = ts;
    map->tiles = xmalloc(sizeof(tile_type) * w * h);

    for(size_t y = 0; y < h; y++) {
        for(size_t x = 0; x < w; x++) {
            int val;
            fscanf(f, "%d", &val);
            map->tiles[y * w + x] = (tile_type)val;
        }
    }
    fclose(f);
    return map;
}

void map_free(map_t *map) {
    if(!map) return;

    free(map->tiles);
    free(map);
    map = NULL;
}

int map_is_solid(map_t *map, int world_x, int world_y) {
    if(!map) {
        LOG_ERR(LOG_CAT_MAP, "Expected map but got NULL");
        return -1;
    }

    int grid_x = (int)floorf((float)world_x / map->tile_size);
    int grid_y = (int)floorf((float)world_y / map->tile_size);

    if(grid_x < 0 || grid_x >= map->width || grid_y < 0 || grid_y >= map->height) {
        return 1;
    }

    return map->tiles[grid_y * map->width + grid_x] == TILE_SOLID;
}

tile_type map_get_tile(const map_t *map, int grid_x, int grid_y) {
    if(grid_x < 0 || grid_x >= map->width || grid_y < 0 || grid_y >= map->height) {
        return TILE_EMPTY;
    }

    return map->tiles[grid_y * map->width + grid_x];
}

int map_grid_to_world_x(map_t *m, int gx) {
    return gx * m->tile_size;
}

int map_grid_to_world_y(map_t *m, int gy) {
    return gy * m->tile_size;
}

int map_world_to_grid_x(map_t *m, int wx) {
    return (int)floorf((float)wx / m->tile_size);
}

int map_world_to_grid_y(map_t *m, int wy) {
    return (int)floorf((float)wy / m->tile_size);
}

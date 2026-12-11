#ifndef MAP_H_
#define MAP_H_

typedef enum {
    TILE_EMPTY = 0,
    TILE_SOLID = 1,
    TILE_PLATFORM = 2
} tile_type;

typedef struct {
    int id;
    int width;
    int height;
    int tile_size;
    tile_type *tiles;
} map_t;

map_t* map_load(const char *filename);
void map_free(map_t *map);

int map_is_solid(map_t *map, int world_x, int world_y);
tile_type map_get_tile(const map_t *map, int grid_x, int grid_y);

int map_grid_to_world_x(map_t *m, int gx);
int map_grid_to_world_y(map_t *m, int gy);

int map_world_to_grid_x(map_t *m, int wx);
int map_world_to_grid_y(map_t *m, int wy);

#endif

#include "camera.h"

int camera_init(camera_t *cam, int width, int height) {
    if(!cam) return 1;

    cam->x = 0;
    cam->y = 0;
    cam->width = width;
    cam->height = height;
    return 0;
}

int camera_update(camera_t *camera, float x, float y, int map_width, int map_height) {
    if(!camera) return 1;

    int mw = map_width  - camera->width;
    int mh = map_height - camera->height;
    if(mw < 0) mw = 0;
    if(mh < 0) mh = 0;

    camera->x = x - camera->width  * 0.5f;
    camera->y = y - camera->height * 0.5f;
    if(camera->x < 0) camera->x = 0;
    if(camera->y < 0) camera->y = 0;
    if(camera->x > mw) camera->x = mw;
    if(camera->y > mh) camera->y = mh;

    return 0;
}

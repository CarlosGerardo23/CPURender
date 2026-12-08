#ifndef CAMERA
#define CAMERA

#include "vector.h"
typedef struct
{
    vec3_t camera_position;
    float fov_factor;
} Camera;

void init_camera(Camera *camera);
vec2_t camera_project(Camera *self, vec3_t point);
#endif
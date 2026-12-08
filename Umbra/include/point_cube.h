#ifndef POINT_CUBE
#define POINT_CUBE

#include <stdint.h>
#include <SDL.h>
#include "vector.h"
#include "raw_sprite.h"
#include "camera.h"
#define CUBE_N_POINTS (9 * 9 * 9)

typedef struct
{
    vec3_t cube_points[CUBE_N_POINTS];
    vec2_t cube_projected_points[CUBE_N_POINTS];
    vec3_t cube_rotation;
} PointCube;

void init_point_cube(PointCube* self);
void draw_point_cube(PointCube* self, uint32_t* color_buffer, int window_width, int window_height);
void update_point_cube(PointCube* self, Camera* cam);

#endif
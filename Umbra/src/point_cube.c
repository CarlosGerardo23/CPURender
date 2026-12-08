#include "point_cube.h"

vec3_t cube_points[CUBE_N_POINTS];
vec2_t cube_projected_points[CUBE_N_POINTS];
vec3_t cube_rotation = {0,0,0};

void init_point_cube(PointCube* self)
{
    int point_count = 0;
    for (float i = -1; i <= 1; i += 0.25)
    {
        for (float j = -1; j <= 1; j += 0.25)
        {
            for (float k = -1; k <= 1; k += 0.25)
            {
                vec3_t new_point = {.x = i, .y = j, .z = k};
                self->cube_points[point_count] = new_point;
                point_count++;
            }
        }
    }
}

void draw_point_cube(PointCube* self, uint32_t* color_buffer, int window_width, int window_height)
{
    for (size_t i = 0; i < CUBE_N_POINTS; i++)
	{
		vec2_t point = self->cube_projected_points[i];
		draw_rect(color_buffer, window_width, window_height, point.x + (window_width / 2), point.y + (window_height / 2), 4, 4, 0xFFFFFF00);
	}
}

void update_point_cube(PointCube* self, Camera* cam)
{
    self->cube_rotation.x += 0.005;
	self->cube_rotation.y += 0.005;
	self->cube_rotation.z += 0.005;

	for (size_t i = 0; i < CUBE_N_POINTS; i++)
	{
		vec3_t point = self->cube_points[i];
		vec3_t transformed_point = rotate_x(point, self->cube_rotation.x);
		transformed_point = rotate_y(transformed_point, self->cube_rotation.y);
		transformed_point = rotate_z(transformed_point, self->cube_rotation.z);

		transformed_point.z -= cam->camera_position.z;

		self->cube_projected_points[i] = camera_project(cam,transformed_point);
	}
}
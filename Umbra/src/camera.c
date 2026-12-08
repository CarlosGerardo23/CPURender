#include "camera.h"

vec3_t camera_position = {0, 0, -10};
float fov_factor = 820;

void init_camera(Camera *camera)
{
	camera->camera_position = (vec3_t){0, 0, -10};
	camera->fov_factor = 820;
}

vec2_t camera_project(Camera *self, vec3_t point)
{
	vec2_t projected =
		{
			.x = (point.x * self->fov_factor) / point.z,
			.y = (point.y * self->fov_factor) / point.z};
	return projected;
}
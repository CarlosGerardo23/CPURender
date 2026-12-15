#ifndef CUBE
#define CUBE

#include "mesh.h"
#include <stdlib.h>
typedef struct
{
	mesh_t mesh;
};

void init_cube(mesh_t* mesh);
void draw_cube(mesh_t* mesh);
void update_cube(mesh_t* mesh);

#endif

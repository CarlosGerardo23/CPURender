#ifndef MESH
#define MESH

#include "vector.h"
typedef struct
{
	int vertex_count;
	int index_count;
	vec3_t* vertex;
	int* index;

}mesh_t;
#endif

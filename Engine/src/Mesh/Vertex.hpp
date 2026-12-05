#ifndef TWE_VERTEX_HPP
#define TWE_VERTEX_HPP

#include <TWOM/TWOM.h>

typedef struct Vertex 
{
    TWOM_Vector3 position;
    TWOM_Vector3 normal;
    TWOM_Vector3 color;
    TWOM_Vector2 textureUVs;
};

#endif
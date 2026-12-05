#ifndef TWE_IMESH_HPP
#define TWE_IMESH_HPP

#include <TWOM/TWOM.h>

class IMesh
{
    public:
        TWOM_Vector vertices;
        TWOM_Vector indices;
        TWOM_Vector textures;

        virtual bool DrawMesh(TWOM_Vector3 position, TWOM_Vector3 rotation, TWOM_Vector3 scale);
};

#endif
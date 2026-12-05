#ifndef TWE_MESH10GL_HPP
#define TWE_MESH10GL_HPP

#include "../IMesh.hpp"

class Mesh10GL : public IMesh
{
    public:
        TWOM_Vector vertices;
        TWOM_Vector indices;
        TWOM_Vector textures;

        bool DrawMesh(TWOM_Vector3 position, TWOM_Vector3 rotation, TWOM_Vector3 scale) override;
};

#endif
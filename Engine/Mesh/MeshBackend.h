
#ifndef TWE_MESH_BACKEND_H
#define TWE_MESH_BACKEND_H

#include <vector>

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

#include "../Rendering/Vertex.h"
#include "../Textures/Material.h"
#include "../Camera/Camera.h"

#include "../Export.h"

namespace TWE
{
    enum class MeshRendererVersion
    {
        OpenGL10,
        OpenGL46
    };


    class TWE_API MeshBackend
    {
    public:
        virtual ~MeshBackend() = default;

        virtual std::vector<Vertex> GetVertices() const = 0;

        virtual std::vector<unsigned int> GetIndices() const = 0;

        virtual std::vector<Material> GetMaterials() const = 0;

        virtual void DrawMesh(
            glm::vec3 position,
            glm::vec3 rotation,
            glm::vec3 scale
        ) = 0;

        virtual void Draw(
            Camera& camera,
            glm::mat4 matrix,
            glm::vec3 translation,
            glm::quat rotation,
            glm::vec3 scale
        ) = 0;
    };
}

#endif

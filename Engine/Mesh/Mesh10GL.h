
#ifndef TWE_MESH_10GL_H
#define TWE_MESH_10GL_H

#include <vector>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>

#include "../Rendering/Vertex.h"
#include "../Textures/Material.h"
#include "../Camera/Camera.h"
#include "MeshBackend.h"

namespace TWE
{
    class TWE_API Mesh10GL final : public MeshBackend
    {
    public:
        Mesh10GL(
            const std::vector<TWE::Vertex>& vertices,
            const std::vector<unsigned int>& indices,
            const std::vector<TWE::Material>& materials
        );

        std::vector<TWE::Vertex> GetVertices() const override;
        std::vector<unsigned int> GetIndices() const override;
        std::vector<TWE::Material> GetMaterials() const;

        void DrawMesh(
            glm::vec3 position,
            glm::vec3 rotation,
            glm::vec3 scale
        ) override;

        void Draw(
            Camera& camera,
            glm::mat4 matrix,
            glm::vec3 translation,
            glm::quat rotation,
            glm::vec3 scale
        ) override;

    private:
        std::vector<TWE::Vertex> vertices;
        std::vector<unsigned int> indices;
        std::vector<TWE::Material> materials;
    };
}

#endif

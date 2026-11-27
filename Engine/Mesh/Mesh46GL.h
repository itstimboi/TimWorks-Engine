#ifndef TWE_MESH_46GL_H
#define TWE_MESH_46GL_H

#include <memory>
#include <vector>

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

#include "MeshBackend.h"
#include "../Rendering/VAO.h"
#include "../Rendering/VBO.h"
#include "../Rendering/EBO.h"

namespace TWE
{
    class TWE_API Mesh46GL final : public MeshBackend
    {
    public:
        Mesh46GL(
            std::vector<Vertex> vertices,
            std::vector<unsigned int> indices,
            std::vector<Material> materials,
            unsigned int instancing = 1,
            std::vector<glm::mat4> instanceMatrix = {}
        );

        ~Mesh46GL() override = default;

        std::vector<Vertex> GetVertices() const override;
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
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
        std::vector<Material> materials;

        VAO vao;

        // Keep the GPU buffers alive for the lifetime of the mesh.
        std::unique_ptr<VBO> vertexVBO;
        std::unique_ptr<VBO> instanceVBO;
        std::unique_ptr<EBO> indexEBO;

        unsigned int instancing = 1;
    };
}

#endif
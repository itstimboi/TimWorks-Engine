
#ifndef TWE_MESH_H
#define TWE_MESH_H

#include <memory>
#include <vector>

#include "MeshBackend.h"

#include "../Export.h"

namespace TWE
{
    class TWE_API Mesh
    {
    public:
        Mesh(
            std::vector<Vertex> vertices,
            std::vector<unsigned int> indices,
            std::vector<Material> materials,
            unsigned int instancing = 1,
            std::vector<glm::mat4> instanceMatrix = {},
            MeshRendererVersion version = MeshRendererVersion::OpenGL10
        );

        ~Mesh();

        Mesh(Mesh&&) noexcept;
        Mesh& operator=(Mesh&&) noexcept;

        Mesh(const Mesh&) = delete;
        Mesh& operator=(const Mesh&) = delete;

        std::vector<Vertex> GetVertices() const;

        std::vector<unsigned int> GetIndices() const;

        std::vector<Material> GetMaterials() const;

        void DrawMesh(
            glm::vec3 position = glm::vec3(0.0f),
            glm::vec3 rotation = glm::vec3(0.0f),
            glm::vec3 scale = glm::vec3(1.0f)
        );

        void Draw(
            Camera& camera,
            glm::mat4 matrix = glm::mat4(1.0f),
            glm::vec3 translation = glm::vec3(0.0f),
            glm::quat rotation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f),
            glm::vec3 scale = glm::vec3(1.0f)
        );

    private:
        std::unique_ptr<MeshBackend> backend;
    };
}

#endif

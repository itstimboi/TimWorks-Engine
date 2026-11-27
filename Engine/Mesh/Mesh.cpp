
#include "Mesh.h"

#include <utility>
#include <iostream>

#include "Mesh46GL.h"
#include "Mesh10GL.h"

namespace TWE
{
    std::unique_ptr<MeshBackend> CreateMeshBackend(
        MeshRendererVersion version,
        std::vector<Vertex> vertices,
        std::vector<unsigned int> indices,
        std::vector<Material> materials,
        unsigned int instancing,
        std::vector<glm::mat4> instanceMatrix
    )
    {
        switch (version)
        {
            case MeshRendererVersion::OpenGL10:
            {
                std::cout << "[Mesh] Selecting OpenGL 1.0 backend.\n";

                auto result = std::make_unique<Mesh10GL>(
                    vertices,
                    indices,
                    materials
                );

                std::cout << "[Mesh] OpenGL 1.0 backend constructed.\n";

                return result;
            }

            case MeshRendererVersion::OpenGL46:
            {
                std::cout << "[Mesh] Selecting OpenGL 4.6 backend.\n";

                auto result = std::make_unique<Mesh46GL>(
                    std::move(vertices),
                    std::move(indices),
                    std::move(materials),
                    instancing,
                    std::move(instanceMatrix)
                );

                std::cout << "[Mesh] OpenGL 4.6 backend constructed.\n";

                return result;
            }
        }

        std::cout << "[Mesh] ERROR: Unknown mesh renderer version.\n";

        return NULL;
    }

    Mesh::Mesh(
        std::vector<Vertex> vertices,
        std::vector<unsigned int> indices,
        std::vector<Material> materials,
        unsigned int instancing,
        std::vector<glm::mat4> instanceMatrix,
        MeshRendererVersion version
    )
        : backend(
            CreateMeshBackend(
                version,
                std::move(vertices),
                std::move(indices),
                std::move(materials),
                instancing,
                std::move(instanceMatrix)
            )
        )
    {
    }

    Mesh::~Mesh() = default;

    Mesh::Mesh(Mesh&&) noexcept = default;

    Mesh& Mesh::operator=(Mesh&&) noexcept = default;

    std::vector<Vertex> Mesh::GetVertices() const
    {
        return backend->GetVertices();
    }

    std::vector<unsigned int> Mesh::GetIndices() const
    {
        return backend->GetIndices();
    }

    std::vector<Material> Mesh::GetMaterials() const
    {
        return backend->GetMaterials();
    }

    void Mesh::DrawMesh(
        glm::vec3 position,
        glm::vec3 rotation,
        glm::vec3 scale
    )
    {
        backend->DrawMesh(position, rotation, scale);
    }

    void Mesh::Draw(
        Camera& camera,
        glm::mat4 matrix,
        glm::vec3 translation,
        glm::quat rotation,
        glm::vec3 scale
    )
    {
        backend->Draw(
            camera,
            matrix,
            translation,
            rotation,
            scale
        );
    }
}

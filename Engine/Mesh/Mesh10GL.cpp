
#include "Mesh10GL.h"

#include <utility>

#include <glad/gl10.h>

#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/quaternion.hpp>

namespace TWE
{
    Mesh10GL::Mesh10GL(
        const std::vector<TWE::Vertex>& vertices,
        const std::vector<unsigned int>& indices,
        const std::vector<TWE::Material>& materials
    )
        : vertices(vertices),
        indices(indices),
        materials(materials)
    {
    }

    std::vector<TWE::Vertex> Mesh10GL::GetVertices() const
    {
        return vertices;
    }

    std::vector<unsigned int> Mesh10GL::GetIndices() const
    {
        return indices;
    }

    std::vector<TWE::Material> Mesh10GL::GetMaterials() const
    {
        return materials;
    }

    void Mesh10GL::DrawMesh(
        glm::vec3 position,
        glm::vec3 rotation,
        glm::vec3 scale
    )
    {
        glPushMatrix();

        glTranslatef(
            position.x,
            position.y,
            position.z
        );

        glRotatef(rotation.x, 1.0f, 0.0f, 0.0f);
        glRotatef(rotation.y, 0.0f, 1.0f, 0.0f);
        glRotatef(rotation.z, 0.0f, 0.0f, 1.0f);

        glScalef(
            scale.x,
            scale.y,
            scale.z
        );

        if (!materials.empty() &&
            !materials[0].textures.empty())
        {
            for (size_t i = 0; i < materials.size(); i++)
            {
                for (size_t j = 0; j < materials[i].textures.size(); j++)
                {
                    materials[i].textures[j].texture->Bind();
                }
            }
        }

        glBegin(GL10_TRIANGL10ES);

        for (unsigned int index : indices)
        {
            if (index >= vertices.size())
            {
                continue;
            }

            const Vertex& v = vertices[index];

            glColor3f(
                v.color.r,
                v.color.g,
                v.color.b
            );

            glNormal3f(
                v.normal.x,
                v.normal.y,
                v.normal.z
            );

            glTexCoord2f(
                v.texUV.x,
                v.texUV.y
            );

            glVertex3f(
                v.position.x,
                v.position.y,
                v.position.z
            );
        }

        glEnd();

        glPopMatrix();
    }

    void Mesh10GL::Draw(
        Camera& camera,
        glm::mat4 matrix,
        glm::vec3 translation,
        glm::quat rotation,
        glm::vec3 scale
    )
    {
        if (!camera.Apply())
            return;

        glm::mat4 modelMatrix = matrix;

        modelMatrix = glm::translate(modelMatrix, translation);
        modelMatrix *= glm::mat4_cast(rotation);
        modelMatrix = glm::scale(modelMatrix, scale);

        glMatrixMode(GL10_MODELVIEW);
        glPushMatrix();

        glMultMatrixf(glm::value_ptr(modelMatrix));

        DrawMesh(
            translation,
            glm::vec3(rotation.x, rotation.y, rotation.z),
            scale
        );

        glPopMatrix();
    }
}

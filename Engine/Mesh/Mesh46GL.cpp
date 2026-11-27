#include "Mesh46GL.h"
#include "../Camera/Camera.h"

#include <cstddef>
#include <string>
#include <utility>

#include <glad/glad46.h>

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/quaternion.hpp>

#include "../Rendering/shaderClass.h"

namespace TWE
{
    // ============================================================
    // Vertex Shader
    // ============================================================

    static const char* vsS = R"GLSL(
        #version 110

        attribute vec3 aPos;
        attribute vec3 aNormal;
        attribute vec3 aColor;
        attribute vec2 aTex;

        // Four consecutive vertex attributes, locations 4 through 7.
        attribute mat4 instanceMatrix;

        varying vec3 crntPos;
        varying vec3 Normal;
        varying vec3 color;
        varying vec2 texCoord;

        uniform mat4 camMatrix;
        uniform mat4 model;
        uniform mat4 translation;
        uniform mat4 rotation;
        uniform mat4 scale;

        uniform bool useInstancing;

        void main()
        {
            mat4 instanceTransform = mat4(1.0);

            if (useInstancing)
            {
                instanceTransform = instanceMatrix;
            }

            mat4 worldTransform =
                model *
                translation *
                rotation *
                scale *
                instanceTransform;

            vec4 worldPosition =
                worldTransform * vec4(aPos, 1.0);

            crntPos = worldPosition.xyz;

            // Handles rotation and uniform scaling.
            // Nonuniform scaling needs an inverse-transpose normal matrix.
            Normal = normalize(
                mat3(worldTransform) * aNormal
            );

            color = aColor;
            texCoord = vec2(aTex.x, 1.0 - aTex.y);

            gl_Position = camMatrix * worldPosition;
        }
    )GLSL";


    // ============================================================
    // Fragment Shader
    // ============================================================

    static const char* fsS = R"GLSL(
        #version 110

        varying vec3 crntPos;
        varying vec3 Normal;
        varying vec3 color;
        varying vec2 texCoord;

        uniform sampler2D diffuse0;
        uniform vec4 lightColor;
        uniform vec3 camPos;
        uniform bool usingLights;

        struct PointLight
        {
            vec3 position;

            float constant;
            float linear;
            float quadratic;

            vec3 ambient;
            vec3 diffuse;

            float specular;
        };

        #define NR_POINT_LIGHTS 16

        uniform PointLight pointLights[NR_POINT_LIGHTS];

        struct SpotLight
        {
            vec3 position;
            vec3 direction;

            float constant;
            float linear;
            float quadratic;

            vec3 ambient;
            vec3 diffuse;

            float innerCone;
            float outerCone;
        };

        #define NR_SPOT_LIGHTS 16

        uniform SpotLight spotLights[NR_SPOT_LIGHTS];


        vec4 pointLight(PointLight light)
        {
            vec3 lightVec = light.position - crntPos;
            float dist = length(lightVec);

            float denominator =
                light.constant +
                light.linear * dist +
                light.quadratic * dist * dist;

            float intensity =
                denominator > 0.0 ? 1.0 / denominator : 1.0;

            vec3 normal = normalize(Normal);
            vec3 lightDirection = normalize(lightVec);

            float diffuse =
                max(dot(normal, lightDirection), 0.0);

            vec3 lighting =
                light.ambient +
                light.diffuse * diffuse * intensity;

            vec4 texColor = texture2D(diffuse0, texCoord);

            return vec4(
                texColor.rgb * lighting,
                texColor.a
            );
        }


        vec4 spotLight(SpotLight light)
        {
            vec3 lightVec = light.position - crntPos;
            float dist = length(lightVec);

            float denominator =
                light.constant +
                light.linear * dist +
                light.quadratic * dist * dist;

            float intensity =
                denominator > 0.0 ? 1.0 / denominator : 1.0;

            vec3 normal = normalize(Normal);
            vec3 lightDirection = normalize(lightVec);

            float diffuse =
                max(dot(normal, lightDirection), 0.0);

            float angle =
                dot(
                    normalize(-light.direction),
                    normalize(-lightVec)
                );

            float coneRange =
                light.innerCone - light.outerCone;

            float coneIntensity =
                coneRange > 0.0
                ? clamp(
                    (angle - light.outerCone) / coneRange,
                    0.0,
                    1.0
                )
                : 0.0;

            vec4 texColor = texture2D(diffuse0, texCoord);

            vec3 lighting =
                light.ambient +
                light.diffuse *
                diffuse *
                intensity *
                coneIntensity;

            return vec4(
                texColor.rgb * lighting,
                texColor.a
            );
        }


        vec4 direcLight()
        {
            float ambient = 0.20;

            vec3 normal = normalize(Normal);
            vec3 lightDirection = normalize(vec3(1.0, 1.0, 0.0));

            float diffuse =
                max(dot(normal, lightDirection), 0.0);

            vec3 viewDirection =
                normalize(camPos - crntPos);

            vec3 reflectionDirection =
                reflect(-lightDirection, normal);

            float specular =
                pow(
                    max(dot(viewDirection, reflectionDirection), 0.0),
                    16.0
                ) * 0.50;

            vec4 texColor = texture2D(diffuse0, texCoord);

            return vec4(
                texColor.rgb * (ambient + diffuse + specular),
                texColor.a
            );
        }


        void main()
        {
            vec4 texColor = texture2D(diffuse0, texCoord);

            if (!usingLights)
            {
                gl_FragColor = texColor * lightColor;
                return;
            }

            vec3 result = texColor.rgb * 0.20;

            result += direcLight().rgb;

            for (int i = 0; i < NR_POINT_LIGHTS; ++i)
            {
                result += pointLight(pointLights[i]).rgb;
            }

            for (int i = 0; i < NR_SPOT_LIGHTS; ++i)
            {
                result += spotLight(spotLights[i]).rgb;
            }

            gl_FragColor = vec4(result, texColor.a) * lightColor;
        }
    )GLSL";


    // ============================================================
    // Shader
    // ============================================================

    static const ShaderAttributeBinding meshAttributes[] =
    {
        {"aPos",          0},
        {"aNormal",       1},
        {"aColor",        2},
        {"aTex",          3},
        {"instanceMatrix", 4}
    };

    static Shader& GetMeshShader()
    {
        static Shader shader(
            ShaderSource{
                vsS,
                fsS,
                meshAttributes,
                static_cast<unsigned int>(
                    sizeof(meshAttributes) / sizeof(meshAttributes[0])
                )
            }
        );

        return shader;
    }


    // ============================================================
    // Constructor
    // ============================================================

    Mesh46GL::Mesh46GL(
        std::vector<TWE::Vertex> vertices,
        std::vector<unsigned int> indices,
        std::vector<Material> materials,
        unsigned int instancing,
        std::vector<glm::mat4> instanceMatrix
    )
        : vertices(std::move(vertices)),
          indices(std::move(indices)),
          materials(std::move(materials)),
          vertexVBO(std::make_unique<VBO>(this->vertices)),
          instanceVBO(std::make_unique<VBO>(instanceMatrix)),
          indexEBO(std::make_unique<EBO>(this->indices)),
          instancing(instancing)
    {
        vao.Bind();

        vertexVBO->Bind();
        indexEBO->Bind();

        vao.LinkAttrib(
            *vertexVBO,
            0,
            3,
            GL_FLOAT,
            sizeof(Vertex),
            reinterpret_cast<void*>(offsetof(Vertex, position))
        );

        vao.LinkAttrib(
            *vertexVBO,
            1,
            3,
            GL_FLOAT,
            sizeof(Vertex),
            reinterpret_cast<void*>(offsetof(Vertex, normal))
        );

        vao.LinkAttrib(
            *vertexVBO,
            2,
            3,
            GL_FLOAT,
            sizeof(Vertex),
            reinterpret_cast<void*>(offsetof(Vertex, color))
        );

        vao.LinkAttrib(
            *vertexVBO,
            3,
            2,
            GL_FLOAT,
            sizeof(Vertex),
            reinterpret_cast<void*>(offsetof(Vertex, texUV))
        );

        if (this->instancing > 1 && !instanceMatrix.empty())
        {
            instanceVBO->Bind();

            glEnableVertexAttribArray(4);
            glVertexAttribPointer(
                4, 4, GL_FLOAT, GL_FALSE,
                sizeof(glm::mat4),
                reinterpret_cast<void*>(0)
            );

            glEnableVertexAttribArray(5);
            glVertexAttribPointer(
                5, 4, GL_FLOAT, GL_FALSE,
                sizeof(glm::mat4),
                reinterpret_cast<void*>(sizeof(glm::vec4))
            );

            glEnableVertexAttribArray(6);
            glVertexAttribPointer(
                6, 4, GL_FLOAT, GL_FALSE,
                sizeof(glm::mat4),
                reinterpret_cast<void*>(2 * sizeof(glm::vec4))
            );

            glEnableVertexAttribArray(7);
            glVertexAttribPointer(
                7, 4, GL_FLOAT, GL_FALSE,
                sizeof(glm::mat4),
                reinterpret_cast<void*>(3 * sizeof(glm::vec4))
            );

            glVertexAttribDivisor(4, 1);
            glVertexAttribDivisor(5, 1);
            glVertexAttribDivisor(6, 1);
            glVertexAttribDivisor(7, 1);
        }

        vao.Unbind();
        vertexVBO->Unbind();
        instanceVBO->Unbind();

        // Keep the element buffer associated with the VAO.
        // Do not unbind GL_ELEMENT_ARRAY_BUFFER while this VAO is bound.
    }


    // ============================================================
    // Getters
    // ============================================================

    std::vector<Vertex> Mesh46GL::GetVertices() const
    {
        return vertices;
    }

    std::vector<unsigned int> Mesh46GL::GetIndices() const
    {
        return indices;
    }

    std::vector<TWE::Material> Mesh46GL::GetMaterials() const
    {
        return materials;
    }

    // ============================================================
    // Camera-Based Draw
    // ============================================================

    void Mesh46GL::Draw(
        Camera& camera,
        glm::mat4 matrix,
        glm::vec3 translation,
        glm::quat rotation,
        glm::vec3 scale
    )
    {
        if (indices.empty() || vertices.empty())
            return;

        Shader& meshShader = GetMeshShader();

        meshShader.Activate();
        vao.Bind();

        // for (unsigned int j = 0; j < materials.size(); ++j)
        // {
        //     unsigned int numDiffuse = 0;

        //     for (unsigned int i = 0;
        //          i < materials[j].textures.size();
        //          ++i)
        //     {
        //         Texture& texture = materials[j].textures[i];
        //         const std::string& type = type;

        //         const std::string uniformName =
        //             type + std::to_string(numDiffuse++);

        //         texture.texUnit(
        //             meshShader,
        //             uniformName.c_str(),
        //             i
        //         );

        //         texture.Bind();
        //     }
        // }

        for (const Material& material : materials)
        {
            unsigned int numDiffuse = 0;

            for (unsigned int i = 0; i < material.textures.size(); ++i)
            {
                const MaterialTexture& materialTexture =
                    material.textures[i];

                if (!materialTexture.texture ||
                    !materialTexture.texture->IsLoaded())
                {
                    continue;
                }

                const std::string uniformName =
                    materialTexture.type +
                    std::to_string(numDiffuse++);

                materialTexture.texture->texUnit(
                    meshShader,
                    uniformName.c_str(),
                    i
                );

                materialTexture.texture->Bind();
            }
        }

        // --------------------------------------------------------
        // Camera
        // --------------------------------------------------------

        if (!camera.Apply(meshShader))
        {
            vao.Unbind();
            return;
        }

        meshShader.SetVec3(
            "camPos",
            camera.Position
        );

        const glm::mat4 trans =
            glm::translate(glm::mat4(1.0f), translation);

        const glm::mat4 rot = glm::mat4_cast(rotation);

        const glm::mat4 sca =
            glm::scale(glm::mat4(1.0f), scale);

        meshShader.SetMat4("model", matrix);
        meshShader.SetMat4("translation", trans);
        meshShader.SetMat4("rotation", rot);
        meshShader.SetMat4("scale", sca);

        if (instancing <= 1)
        {
            const glm::mat4 trans =
                glm::translate(glm::mat4(1.0f), translation);

            const glm::mat4 rot = glm::mat4_cast(rotation);

            const glm::mat4 sca =
                glm::scale(glm::mat4(1.0f), scale);

            meshShader.SetMat4("translation", trans);
            meshShader.SetMat4("rotation", rot);
            meshShader.SetMat4("scale", sca);

            glDrawElements(
                GL_TRIANGLES,
                static_cast<GLsizei>(indices.size()),
                GL_UNSIGNED_INT,
                NULL
            );
        }
        else
        {
            glDrawElementsInstanced(
                GL_TRIANGLES,
                static_cast<GLsizei>(indices.size()),
                GL_UNSIGNED_INT,
                NULL,
                static_cast<GLsizei>(instancing)
            );
        }

        vao.Unbind();
    }


    // ============================================================
    // Camera-Free Draw
    // ============================================================

    void Mesh46GL::DrawMesh(
        glm::vec3 position,
        glm::vec3 rotation,
        glm::vec3 scale
    )
    {
        if (indices.empty() || vertices.empty())
            return;

        Shader& meshShader = GetMeshShader();

        meshShader.Activate();
        vao.Bind();

        const glm::mat4 trans =
            glm::translate(glm::mat4(1.0f), position);

        const glm::mat4 rot =
            glm::mat4_cast(
                glm::quat(glm::radians(rotation))
            );

        const glm::mat4 sca =
            glm::scale(glm::mat4(1.0f), scale);

        meshShader.SetMat4("model", glm::mat4(1.0f));
        meshShader.SetMat4("translation", trans);
        meshShader.SetMat4("rotation", rot);
        meshShader.SetMat4("scale", sca);
        meshShader.SetMat4("camMatrix", glm::mat4(1.0f));
        meshShader.SetVec3("camPos", glm::vec3(0.0f, 0.0f, 0.0f));

        // for (unsigned int j = 0; j < materials.size(); ++j)
        // {
        //     unsigned int numDiffuse = 0;

        //     for (unsigned int i = 0;
        //          i < materials[j].tex.size();
        //          ++i)
        //     {
        //         Texture& texture = materials[j].tex[i];

        //         const std::string uniformName =
        //             texture.type + std::to_string(numDiffuse++);

        //         texture.texUnit(
        //             meshShader,
        //             uniformName.c_str(),
        //             i
        //         );

        //         texture.Bind();
        //     }
        // }

        for (const Material& material : materials)
        {
            unsigned int numDiffuse = 0;

            for (unsigned int i = 0; i < material.textures.size(); ++i)
            {
                const MaterialTexture& materialTexture =
                    material.textures[i];

                if (!materialTexture.texture ||
                    !materialTexture.texture->IsLoaded())
                {
                    continue;
                }

                const std::string uniformName =
                    materialTexture.type +
                    std::to_string(numDiffuse++);

                materialTexture.texture->texUnit(
                    meshShader,
                    uniformName.c_str(),
                    i
                );

                materialTexture.texture->Bind();
            }
        }

        if (instancing <= 1)
        {
            glDrawElements(
                GL_TRIANGLES,
                static_cast<GLsizei>(indices.size()),
                GL_UNSIGNED_INT,
                NULL
            );
        }
        else
        {
            glDrawElementsInstanced(
                GL_TRIANGLES,
                static_cast<GLsizei>(indices.size()),
                GL_UNSIGNED_INT,
                NULL,
                static_cast<GLsizei>(instancing)
            );
        }

        vao.Unbind();
    }
}

#pragma once

#include <string>

#include <glm/glm.hpp>

#include "../Export.h"

namespace TWE
{
    enum class ShaderLanguage
    {
        Auto,

        GLSL,
        HLSL,
        DXAssembly
    };

    struct ShaderAttributeBinding
    {
        const char* name;
        unsigned int location;
    };

    struct ShaderSource
    {
        const char* vertex;
        const char* fragment;

        const ShaderAttributeBinding* attributes;
        unsigned int attributeCount;

        ShaderSource()
            : vertex(NULL),
            fragment(NULL),
            attributes(NULL),
            attributeCount(0)
        {
        }

        ShaderSource(
            const char* vertex,
            const char* fragment,
            const ShaderAttributeBinding* attributes,
            unsigned int attributeCount
        )
            : vertex(vertex),
            fragment(fragment),
            attributes(attributes),
            attributeCount(attributeCount)
        {
        }
    };

    class Shader
    {
    public:

        Shader(
            const char* vertexFile,
            const char* fragmentFile,
            ShaderLanguage language = ShaderLanguage::Auto
        );

        Shader(
            ShaderSource source,
            ShaderLanguage language = ShaderLanguage::Auto
        );


        ~Shader();


#ifdef CPP_LEGACY
        Shader(const Shader&) = throw();
        Shader& operator=(const Shader&) = throw();
    #else
        Shader(const Shader&) = delete;
        Shader& operator=(const Shader&) = delete;
#endif

        Shader(Shader&& other) throw();
        Shader& operator=(Shader&& other) throw();
        
        
        // Shader(Shader&& other) throw();
        // Shader& operator=(Shader&& other) throw();


        void Activate();
        void Delete();


        void SetBool(
            const std::string& name,
            bool value
        );

        void SetInt(
            const std::string& name,
            int value
        );

        void SetFloat(
            const std::string& name,
            float value
        );

        void SetVec3(
            const std::string& name,
            const glm::vec3& value
        );

        void SetVec4(
            const std::string& name,
            const glm::vec4& value
        );

        void SetMat4(
            const std::string& name,
            const glm::mat4& value
        );


        ShaderLanguage GetLanguage() const;


    private:

        struct Backend;

        Backend* backend = NULL;

        ShaderLanguage language = ShaderLanguage::Auto;
    };


    std::string get_file_contents(
        const char* filename
    );
}
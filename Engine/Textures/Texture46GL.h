
#pragma once

#include <string>

#include "Rendering/shaderClass.h"

#include "../Export.h"

#include "TextureBackend.h"

namespace TWE
{
    class TWE_API TextureGL46 final : public ITextureBackend
    {
    public:
        unsigned int ID = 0;
        std::string type = "diffuse";
        unsigned int unit = 0;

        // Load from an image file.
        TextureGL46(
            const char* image,
            const char* texType = "diffuse",
            unsigned int textureUnit = 0
        );

        // Load from encoded image bytes.
        TextureGL46(
            const unsigned char* imageData,
            int imageSize,
            const char* texType = "diffuse",
            unsigned int textureUnit = 0
        );

        ~TextureGL46();

        // Texture unit is an index: 0, 1, 2, etc.
        void SetUnit(
            Shader& shader,
            const char* uniform,
            unsigned int unit
        ) override;

        void Bind() const override;
        void UnBind() const override;
        void Delete();

        bool IsLoaded() const override
        {
            return ID != 0;
        }

        // Texture objects must not be copied.
        TextureGL46(const TextureGL46&) = delete;
        TextureGL46& operator=(const TextureGL46&) = delete;

        // Moving transfers ownership of the GL texture.
        TextureGL46(TextureGL46&& other) noexcept;
        TextureGL46& operator=(TextureGL46&& other) noexcept;
    };
}

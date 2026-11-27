
#pragma once

#include <memory>
#include <vector>
#include <cstdint>

#include "../Rendering/shaderClass.h"
#include "TextureBackend.h"
#include "../Export.h"

namespace TWE
{
    class TWE_API Texture
    {
    public:
        Texture() = default;

        // Load from file.
        Texture(
            const char* filename,
            const char* texType = "diffuse",
            unsigned int textureUnit = 0,
            bool bilinearFiltering = true
        );

        // Load from embedded image bytes.
        Texture(
            const unsigned char* imageData,
            int imageSize,
            const char* texType = "diffuse",
            unsigned int textureUnit = 0,
            bool bilinearFiltering = true
        );

        // Load from a vector of encoded image bytes.
        Texture(
            const std::vector<uint8_t>& imageData,
            const char* texType = "diffuse",
            unsigned int textureUnit = 0,
            bool bilinearFiltering = true
        );

        ~Texture() = default;

        // Texture operations.
        void Bind() const;
        void UnBind() const;
        void Delete();

        // Shader sampler assignment (GL46).
        void texUnit(
            Shader& shader,
            const char* uniform,
            unsigned int unit
        );

        bool IsLoaded() const;

        explicit operator bool() const
        {
            return IsLoaded();
        }

        // Prevent copying GPU resources.
        Texture(const Texture&) = delete;
        Texture& operator=(const Texture&) = delete;

        // Allow ownership transfer.
        Texture(Texture&& other) noexcept = default;
        Texture& operator=(Texture&& other) noexcept = default;

    private:
        std::unique_ptr<ITextureBackend> backend;

        void CreateFromFile(
            const char* filename,
            const char* texType,
            unsigned int textureUnit,
            bool bilinearFiltering
        );

        void CreateFromMemory(
            const unsigned char* imageData,
            int imageSize,
            const char* texType,
            unsigned int textureUnit,
            bool bilinearFiltering
        );
    };

}

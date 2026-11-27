
#pragma once

#include <cstdint>
#include <vector>

#include "TextureBackend.h"

#include "../Export.h"

namespace TWE
{
    class TWE_API Texture10GL final : public ITextureBackend
    {
    public:
        Texture10GL() = default;

        // Load from an image file.
        explicit Texture10GL(
            const char* filename,
            bool bilinearFiltering = false
        );

        // Load from encoded image bytes, such as a PAK entry.
        explicit Texture10GL(
            const std::vector<uint8_t>& imageData,
            bool bilinearFiltering = false
        );

        ~Texture10GL() = default;

        // Upload this image into the current OpenGL 1.0 texture state.
        void Bind() const override;

        // Disable fixed-function 2D texturing.
        void UnBind() const override;

        void Delete() override
        {
            pixels.clear();
            pixels.shrink_to_fit();

            texW = 0;
            texH = 0;
        }

        // bool IsLoaded() const override
        // {
        //     return !pixels.empty() && texW > 0 && texH > 0;
        // }

        int GetWidth() const
        {
            return texW;
        }

        int GetHeight() const
        {
            return texH;
        }

        // bool IsLoaded() const override
        // {
        //     for (int i = 0; i < pixels.size(); i++)
        //     {
        //         return !pixels[i] && !texW && !texH;
        //     }

        //     return true;
        // }

        bool IsLoaded() const override
        {
            return !pixels.empty() && texW > 0 && texH > 0;
        }

        void SetUnit(
            Shader& shader,
            const char* uniform,
            unsigned int unit
        ) override
        {
            // OpenGL 1.0 fixed-function rendering
            // does not use shader sampler uniforms.
            (void)shader;
            (void)uniform;
            (void)unit;
        }

    private:
        std::vector<uint8_t> pixels;
        
        unsigned int textureID = 0;

        int texW = 0;
        int texH = 0;

        bool bilinearFiltering = false;

        bool LoadFromMemory(
            const unsigned char* imageData,
            int imageSize
        );
    };
}
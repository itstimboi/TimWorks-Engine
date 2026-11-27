
#include "Texture10GL.h"

#include <glad/gl10.h>
#include "stb/stb_image.h"

#include <iostream>
#include <limits>

namespace TWE
{

    Texture10GL::Texture10GL(
        const char* filename,
        bool filtering
    )
        : bilinearFiltering(filtering)
    {
        if (!filename || filename[0] == '\0')
        {
            std::cerr
                << "[TimWorks GL10] Invalid texture filename.\n";
            return;
        }

        int width = 0;
        int height = 0;
        int channels = 0;

        stbi_set_flip_vertically_on_load(true);

        // Request RGBA so every uploaded texture has a consistent format.
        unsigned char* data = stbi_load(
            filename,
            &width,
            &height,
            &channels,
            STBI_rgb_alpha
        );

        if (!data)
        {
            std::cerr
                << "[TimWorks GL1010] Failed to load texture: "
                << filename << '\n'
                << stbi_failure_reason() << '\n';
            return;
        }

        if (width <= 0 || height <= 0)
        {
            stbi_image_free(data);
            return;
        }

        const size_t pixelCount =
            static_cast<size_t>(width) *
            static_cast<size_t>(height);

        if (pixelCount >
            std::numeric_limits<size_t>::max() / 4)
        {
            stbi_image_free(data);
            return;
        }

        const size_t byteCount = pixelCount * 4;

        pixels.assign(data, data + byteCount);

        texW = width;
        texH = height;

        stbi_image_free(data);
    }

    Texture10GL::Texture10GL(
        const std::vector<uint8_t>& imageData,
        bool filtering
    )
        : bilinearFiltering(filtering)
    {
        std::cout << "[Texture10GL] Embedded constructor entered."
                << std::endl;

        std::cout << "[Texture10GL] Image size: "
                << imageData.size() << std::endl;

        if (imageData.empty() ||
            imageData.size() >
                static_cast<size_t>(
                    std::numeric_limits<int>::max()
                ))
        {
            std::cerr
                << "[Texture10GL] Invalid embedded texture data."
                << std::endl;
            return;
        }

        std::cout << "[Texture10GL] Calling LoadFromMemory..."
                << std::endl;

        const bool result = LoadFromMemory(
            imageData.data(),
            static_cast<int>(imageData.size())
        );

        std::cout << "[Texture10GL] LoadFromMemory returned: "
                << result << std::endl;

        std::cout << "[Texture10GL] Dimensions: "
                << texW << "x" << texH << std::endl;

        std::cout << "[Texture10GL] Constructor finished."
                << std::endl;
    }

    bool Texture10GL::LoadFromMemory(
        const unsigned char* imageData,
        int imageSize
    )
    {
        std::cout << "[Texture10GL] LoadFromMemory entered."
                << std::endl;

        if (!imageData || imageSize <= 0)
        {
            std::cerr << "[Texture10GL] Invalid image data."
                    << std::endl;
            return false;
        }

        std::cout << "[Texture10GL] Image size: "
                << imageSize << std::endl;

        int width = 0;
        int height = 0;
        int channels = 0;

        std::cout << "[Texture10GL] Setting vertical flip..."
                << std::endl;

        stbi_set_flip_vertically_on_load(true);

        std::cout << "[Texture10GL] Calling stbi_load_from_memory..."
                << std::endl;

        unsigned char* data = stbi_load_from_memory(
            imageData,
            imageSize,
            &width,
            &height,
            &channels,
            STBI_rgb_alpha
        );

        std::cout << "[Texture10GL] stbi_load_from_memory returned: "
                << static_cast<void*>(data) << std::endl;

        if (!data)
        {
            std::cerr
                << "[Texture10GL] Failed to decode embedded texture.\n"
                << stbi_failure_reason() << std::endl;

            return false;
        }

        std::cout << "[Texture10GL] Image dimensions: "
                << width << "x" << height << std::endl;

        std::cout << "[Texture10GL] Original channels: "
                << channels << std::endl;

        if (width <= 0 || height <= 0)
        {
            stbi_image_free(data);
            return false;
        }

        const size_t pixelCount =
            static_cast<size_t>(width) *
            static_cast<size_t>(height);

        if (pixelCount >
            std::numeric_limits<size_t>::max() / 4)
        {
            stbi_image_free(data);
            return false;
        }

        const size_t byteCount = pixelCount * 4;

        std::cout << "[Texture10GL] Copying "
                << byteCount << " pixel bytes..."
                << std::endl;

        pixels.assign(data, data + byteCount);

        std::cout << "[Texture10GL] Pixel copy complete."
                << std::endl;

        texW = width;
        texH = height;

        stbi_image_free(data);

        std::cout << "[Texture10GL] Image memory released."
                << std::endl;

        return true;
    }

    void Texture10GL::Bind() const
    {
        if (!IsLoaded())
            return;

        glEnable(GL10_TEXTURE_2D);

        glTexParameteri(
            GL10_TEXTURE_2D,
            GL10_TEXTURE_MIN_FILTER,
            bilinearFiltering ? GL10_LINEAR : GL10_NEAREST
        );

        glTexParameteri(
            GL10_TEXTURE_2D,
            GL10_TEXTURE_MAG_FILTER,
            bilinearFiltering ? GL10_LINEAR : GL10_NEAREST
        );

        glTexParameteri(
            GL10_TEXTURE_2D,
            GL10_TEXTURE_WRAP_S,
            GL10_REPEAT
        );

        glTexParameteri(
            GL10_TEXTURE_2D,
            GL10_TEXTURE_WRAP_T,
            GL10_REPEAT
        );

        glPixelStorei(GL10_UNPACK_ALIGNMENT, 1);

        glTexImage2D(
            GL10_TEXTURE_2D,
            0,
            GL10_RGBA,
            texW,
            texH,
            0,
            GL10_RGBA,
            GL10_UNSIGNED_BYTE,
            pixels.data()
        );

        glPixelStorei(GL10_UNPACK_ALIGNMENT, 4);
    }

    void Texture10GL::UnBind() const
    {
        glDisable(GL10_TEXTURE_2D);
    }
}

#include "Texture46GL.h"

#include <glad/glad46.h>
#include "stb/stb_image.h"

#include <iostream>
#include <utility>

namespace TWE
{
    namespace
    {
        bool UploadTexture(
            unsigned int& textureID,
            const unsigned char* pixels,
            int width,
            int height,
            int channels
        )
        {
            if (!pixels || width <= 0 || height <= 0)
            {
                std::cerr
                    << "[TimWorks] Invalid texture image data.\n";
                return false;
            }

            GLenum format = GL_RGBA;
            GLenum internalFormat = GL_RGBA8;

            switch (channels)
            {
                case 1:
                    format = GL_RED;
                    internalFormat = GL_R8;
                    break;

                case 3:
                    format = GL_RGB;
                    internalFormat = GL_RGB8;
                    break;

                case 4:
                    format = GL_RGBA;
                    internalFormat = GL_RGBA8;
                    break;

                default:
                    std::cerr
                        << "[TimWorks] Unsupported channel count: "
                        << channels << '\n';
                    return false;
            }

            GLint previousAlignment = 4;
            GLint previousTexture = 0;
            GLint previousActiveTexture = GL_TEXTURE0;

            glGetIntegerv(
                GL_UNPACK_ALIGNMENT,
                &previousAlignment
            );

            glGetIntegerv(
                GL_TEXTURE_BINDING_2D,
                &previousTexture
            );

            glGetIntegerv(
                GL_ACTIVE_TEXTURE,
                &previousActiveTexture
            );

            glGenTextures(1, &textureID);

            if (textureID == 0)
            {
                std::cerr
                    << "[TimWorks] Failed to create texture.\n";
                return false;
            }

            glBindTexture(GL_TEXTURE_2D, textureID);

            glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

            glTexParameteri(
                GL_TEXTURE_2D,
                GL_TEXTURE_MIN_FILTER,
                GL_LINEAR_MIPMAP_LINEAR
            );

            glTexParameteri(
                GL_TEXTURE_2D,
                GL_TEXTURE_MAG_FILTER,
                GL_LINEAR
            );

            glTexParameteri(
                GL_TEXTURE_2D,
                GL_TEXTURE_WRAP_S,
                GL_REPEAT
            );

            glTexParameteri(
                GL_TEXTURE_2D,
                GL_TEXTURE_WRAP_T,
                GL_REPEAT
            );

            glTexImage2D(
                GL_TEXTURE_2D,
                0,
                static_cast<GLint>(internalFormat),
                width,
                height,
                0,
                format,
                GL_UNSIGNED_BYTE,
                pixels
            );

            glGenerateMipmap(GL_TEXTURE_2D);

            glPixelStorei(
                GL_UNPACK_ALIGNMENT,
                previousAlignment
            );

            glBindTexture(
                GL_TEXTURE_2D,
                static_cast<GLuint>(previousTexture)
            );

            glActiveTexture(
                static_cast<GLenum>(previousActiveTexture)
            );

            return true;
        }

        void ReportDecodeFailure(const char* source)
        {
            std::cerr
                << "[TimWorks] Failed to decode texture: "
                << (source ? source : "(memory)")
                << ". "
                << stbi_failure_reason()
                << '\n';
        }
    }

    TextureGL46::TextureGL46(
        const char* image,
        const char* texType,
        unsigned int textureUnit
    )
        : type(texType ? texType : "diffuse"),
          unit(textureUnit)
    {
        if (!image || image[0] == '\0')
        {
            std::cerr
                << "[TimWorks] Invalid texture filename.\n";
            return;
        }

        int width = 0;
        int height = 0;
        int channels = 0;

        stbi_set_flip_vertically_on_load(true);

        unsigned char* pixels = stbi_load(
            image,
            &width,
            &height,
            &channels,
            0
        );

        if (!pixels)
        {
            ReportDecodeFailure(image);
            return;
        }

        UploadTexture(
            ID,
            pixels,
            width,
            height,
            channels
        );

        stbi_image_free(pixels);
    }

    TextureGL46::TextureGL46(
        const unsigned char* imageData,
        int imageSize,
        const char* texType,
        unsigned int textureUnit
    )
        : type(texType ? texType : "diffuse"),
          unit(textureUnit)
    {
        if (!imageData || imageSize <= 0)
        {
            std::cerr
                << "[TimWorks] Empty embedded texture.\n";
            return;
        }

        int width = 0;
        int height = 0;
        int channels = 0;

        stbi_set_flip_vertically_on_load(true);

        unsigned char* pixels = stbi_load_from_memory(
            imageData,
            imageSize,
            &width,
            &height,
            &channels,
            0
        );

        if (!pixels)
        {
            ReportDecodeFailure("(embedded image)");
            return;
        }

        UploadTexture(
            ID,
            pixels,
            width,
            height,
            channels
        );

        stbi_image_free(pixels);
    }

    TextureGL46::~TextureGL46()
    {
        Delete();
    }

    void TextureGL46::SetUnit(
        Shader& shader,
        const char* uniform,
        unsigned int unit
    )
    {
        if (!uniform)
            return;

        shader.Activate();

        shader.SetInt(
            uniform,
            static_cast<int>(unit)
        );
    }

    void TextureGL46::Bind() const
    {
        if (ID == 0)
            return;

        glActiveTexture(GL_TEXTURE0 + unit);
        glBindTexture(GL_TEXTURE_2D, ID);
    }

    void TextureGL46::UnBind() const
    {
        glActiveTexture(GL_TEXTURE0 + unit);
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    void TextureGL46::Delete()
    {
        if (ID != 0)
        {
            glDeleteTextures(1, &ID);
            ID = 0;
        }
    }

    TextureGL46::TextureGL46(
        TextureGL46&& other
    ) noexcept
        : ID(other.ID),
          type(std::move(other.type)),
          unit(other.unit)
    {
        other.ID = 0;
    }

    TextureGL46& TextureGL46::operator=(
        TextureGL46&& other
    ) noexcept
    {
        if (this != &other)
        {
            Delete();

            ID = other.ID;
            type = std::move(other.type);
            unit = other.unit;

            other.ID = 0;
        }

        return *this;
    }
}

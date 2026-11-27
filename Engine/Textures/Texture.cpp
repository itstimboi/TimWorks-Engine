
#include "Texture.h"

#include "Texture46GL.h"
#include "Texture10GL.h"

// Use your engine's graphics selection declarations.
#include "../Graphics/Graphics.h"

#include <iostream>
#include <limits>

namespace TWE
{
    namespace
    {
        std::unique_ptr<ITextureBackend> CreateTextureBackend(
            const unsigned char* imageData,
            int imageSize,
            const char* filename,
            const char* texType,
            unsigned int textureUnit,
            bool bilinearFiltering
        )
        {
            std::cerr << "[Texture] CreateTextureBackend entered.\n";

            std::cerr << "[Texture] imageData: "
                    << static_cast<const void*>(imageData) << '\n';

            std::cerr << "[Texture] imageSize: "
                    << imageSize << '\n';

            std::cerr << "[Texture] filename: "
                    << (filename ? filename : "(null)") << '\n';

            std::cerr << "[Texture] About to call GetGLRenderer()\n";

            const GLRenderer renderer = GetGLRenderer();

            std::cerr << "[Texture] GetGLRenderer() returned successfully.\n";

            std::cerr << "[Texture] Renderer value: "
                    << static_cast<int>(renderer) << '\n';

            switch (renderer)
            {
                case GLRenderer::gl46:
                {
                    std::cerr << "[Texture] Selecting GL46 backend.\n";

                    if (filename)
                    {
                        return std::make_unique<TextureGL46>(
                            filename, texType, textureUnit
                        );
                    }

                    return std::make_unique<TextureGL46>(
                        imageData, imageSize, texType, textureUnit
                    );
                }

                case GLRenderer::gl10:
                {
                    std::cerr << "[Texture] Selecting GL10 backend.\n";

                    if (filename)
                    {
                        return std::make_unique<Texture10GL>(
                            filename, bilinearFiltering
                        );
                    }

                    if (!imageData || imageSize <= 0)
                    {
                        std::cerr << "[Texture] Invalid memory image input.\n";
                        return NULL;
                    }

                    std::cerr << "[Texture] Copying image bytes...\n";

                    std::vector<uint8_t> bytes(
                        imageData,
                        imageData + imageSize
                    );

                    std::cerr << "[Texture] Byte copy complete. Size: "
                            << bytes.size() << '\n';

                    std::cerr << "[Texture] Constructing Texture10GL...\n";

                    auto result = std::make_unique<Texture10GL>(
                        bytes,
                        bilinearFiltering
                    );

                    std::cerr << "[Texture] Texture10GL constructor returned.\n";

                    return result;
                }

                default:
                {
                    std::cerr
                        << "[Texture] No supported OpenGL texture backend.\n";

                    return NULL;
                }
            }
        }
    }

    Texture::Texture(
        const char* filename,
        const char* texType,
        unsigned int textureUnit,
        bool bilinearFiltering
    )
    {
        CreateFromFile(
            filename,
            texType,
            textureUnit,
            bilinearFiltering
        );
    }

    Texture::Texture(
        const unsigned char* imageData,
        int imageSize,
        const char* texType,
        unsigned int textureUnit,
        bool bilinearFiltering
    )
    {
        std::cerr << "[Texture] Memory constructor entered.\n";

        std::cerr << "[Texture] Image size: "
                << imageSize << '\n';

        std::cerr << "[Texture] Calling CreateFromMemory...\n";

        CreateFromMemory(
            imageData,
            imageSize,
            texType,
            textureUnit,
            bilinearFiltering
        );

        std::cerr << "[Texture] CreateFromMemory returned.\n";
    }

    Texture::Texture(
        const std::vector<uint8_t>& imageData,
        const char* texType,
        unsigned int textureUnit,
        bool bilinearFiltering
    )
    {
        if (imageData.empty() ||
            imageData.size() >
                static_cast<size_t>(
                    std::numeric_limits<int>::max()
                ))
        {
            std::cerr
                << "[TimWorks] Invalid embedded texture data.\n";
            return;
        }

        CreateFromMemory(
            imageData.data(),
            static_cast<int>(imageData.size()),
            texType,
            textureUnit,
            bilinearFiltering
        );
    }

    void Texture::CreateFromFile(
        const char* filename,
        const char* texType,
        unsigned int textureUnit,
        bool bilinearFiltering
    )
    {
        if (!filename || filename[0] == '\0')
        {
            std::cerr
                << "[TimWorks] Invalid texture filename.\n";
            return;
        }

        // A null imageData indicates file loading.
        backend = CreateTextureBackend(
            NULL,
            0,
            filename,
            texType,
            textureUnit,
            bilinearFiltering
        );
    }

    // Texture::Texture(
    //     const unsigned char* imageData,
    //     int imageSize,
    //     const char* texType,
    //     unsigned int textureUnit,
    //     bool bilinearFiltering
    // )
    // {
    //     std::cerr << "[Texture] Memory constructor entered.\n";
    //
    //     std::cerr << "[Texture] Image size: "
    //             << imageSize << '\n';
    //
    //     std::cerr << "[Texture] Calling CreateFromMemory...\n";
    //
    //     CreateFromMemory(
    //         imageData,
    //         imageSize,
    //         texType,
    //         textureUnit,
    //         bilinearFiltering
    //     );
    // 
    //     std::cerr << "[Texture] CreateFromMemory returned.\n";
    // }

    void Texture::Bind() const
    {
        if (backend)
            backend->Bind();
    }

    void Texture::UnBind() const
    {
        if (backend)
            backend->UnBind();
    }

    void Texture::Delete()
    {
        if (backend)
        {
            backend->Delete();
            backend.reset();
        }
    }

    void Texture::texUnit(
        Shader& shader,
        const char* uniform,
        unsigned int unit
    )
    {
        if (backend)
        {
            backend->SetUnit(
                shader,
                uniform,
                unit
            );
        }
    }

    bool Texture::IsLoaded() const
    {
        std::cerr << "[Texture] IsLoaded() called.\n";

        if (!backend)
        {
            std::cerr << "[Texture] Backend is null.\n";
            return false;
        }

        std::cerr << "[Texture] Backend exists.\n";

        const bool loaded = backend->IsLoaded();

        std::cerr << "[Texture] Backend IsLoaded(): "
                << loaded << '\n';

        return loaded;
    }

    void Texture::CreateFromMemory(
        const unsigned char* imageData,
        int imageSize,
        const char* texType,
        unsigned int textureUnit,
        bool bilinearFiltering
    )
    {
        std::cerr << "[Texture] CreateFromMemory entered.\n";

        if (!imageData || imageSize <= 0)
        {
            std::cerr << "[Texture] Invalid image data.\n";
            return;
        }

        std::cerr << "[Texture] Calling CreateTextureBackend...\n";

        backend = CreateTextureBackend(
            imageData,
            imageSize,
            NULL,
            texType,
            textureUnit,
            bilinearFiltering
        );

        std::cerr << "[Texture] Backend creation returned. Backend: "
                << (backend ? "valid" : "null") << '\n';
    }
}

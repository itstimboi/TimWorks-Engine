
#pragma once

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "Texture.h"
#include "../Export.h"

namespace TWE
{
    struct MaterialTexture
    {
        std::shared_ptr<Texture> texture;
        std::string type = "diffuse";
    };

    class TWE_API Material
    {
    public:
        std::vector<MaterialTexture> textures;

        Material() = default;

        void AddTexture(
            std::shared_ptr<Texture> texture,
            const std::string& type = "diffuse"
        )
        {
            textures.push_back({
                std::move(texture),
                type
            });
        }
    };
}

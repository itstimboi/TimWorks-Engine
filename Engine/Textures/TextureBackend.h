
#pragma once

#include "../Export.h"

namespace TWE
{
    class Shader;

    class TWE_API ITextureBackend
    {
    public:
        virtual ~ITextureBackend() = default;

        virtual void Bind() const = 0;
        virtual void UnBind() const = 0;
        virtual void Delete() = 0;

        virtual bool IsLoaded() const = 0;

        virtual void SetUnit(
            Shader& shader,
            const char* uniform,
            unsigned int unit
        ) = 0;
    };
}

#pragma once

#include "VBO.h"

#include "../Export.h"

namespace TWE
{

class TWE_API VAO
{
public:

    unsigned int ID = 0;

    VAO();

    ~VAO();

    VAO(const VAO&) = delete;
	VAO& operator=(const VAO&) = delete;

	VAO(VAO&& other) noexcept;
	VAO& operator=(VAO&& other) noexcept;

    void LinkAttrib(
        VBO& vbo,
        unsigned int layout,
        unsigned int numComponents,
        unsigned int type,
        signed long long int stride,
        void* offset
    );

    void Bind();
    void Unbind();

    void Delete();
};

};
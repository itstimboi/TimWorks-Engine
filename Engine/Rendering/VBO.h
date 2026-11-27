#pragma once

#include <vector>

#include "Rendering/Vertex.h"

#include "../Export.h"
namespace TWE
{
class TWE_API VBO
{
public:

    unsigned int ID = 0;

    VBO(std::vector<TWE::Vertex>& vertices);
    VBO(std::vector<glm::mat4>& matrices);

    ~VBO();

    VBO(const VBO&) = delete;
    VBO& operator=(const VBO&) = delete;

    void Bind();
    void Unbind();

    void Delete();
};

};
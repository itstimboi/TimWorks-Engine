#pragma once

#include <vector>

#include "../Export.h"

namespace TWE
{

class TWE_API EBO
{
public:

    unsigned int ID = 0;

    EBO(std::vector<unsigned int>& indices);

    ~EBO();

    EBO(const EBO&) = delete;
    EBO& operator=(const EBO&) = delete;

    void Bind();
    void Unbind();

    void Delete();
};

};
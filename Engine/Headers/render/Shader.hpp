#pragma once

#include "Export.hpp"

class REQUIEM_API RShader 
{
public:
    unsigned int ShaderID;
    RShader(const char* vertPath, const char* fragPath);
};
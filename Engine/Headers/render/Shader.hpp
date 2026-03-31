#pragma once

#include "Export.hpp"
#include "Math/Matrix4.hpp"
#include "Math/Vector2.hpp"
#include "Math/Color.hpp"

class REQUIEM_API RShader 
{
public:
    unsigned int ShaderID;
    RShader(const char* vertPath, const char* fragPath);
    void SetVector2F(const char* name, const RVector2 &vector);
    void SetUniform3F(const char* name, float x, float y, float z);
    void SetMatrix4(const char* name, const RMatrix4& matrix);
    void SetUniformColor(const char* name, const RColor4& color);
    void SetAsDefault();
};
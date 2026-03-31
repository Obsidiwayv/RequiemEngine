#include "render/Shader.hpp"
#include "Math/Matrix4.hpp"
#include "glad/gl.h"
#include <fstream>
#include <sstream>
#include <string>

RShader::RShader(const char* vertPath, const char* fragPath)
{
    std::string VertC;
    std::string FragC;

    std::ifstream ShaderVertFile;
    std::ifstream ShaderFragFile;

    ShaderVertFile.open(vertPath);
    ShaderFragFile.open(fragPath);

    std::stringstream StreamVert, StreamFrag;

    StreamVert << ShaderVertFile.rdbuf(); 
    StreamFrag << ShaderFragFile.rdbuf();

    ShaderVertFile.close();
    ShaderFragFile.close();

    VertC = StreamVert.str();
    FragC = StreamFrag.str();

    const char* cVertCode = VertC.c_str();
    const char* cFragCode = FragC.c_str();

    unsigned int Vertex, Frag;
    Vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(Vertex, 1, &cVertCode, NULL);
    glCompileShader(Vertex);

    Frag = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(Frag, 1, &cFragCode, NULL);
    glCompileShader(Frag);

    ShaderID = glCreateProgram();
    glAttachShader(ShaderID, Vertex);
    glAttachShader(ShaderID, Frag);
    glLinkProgram(ShaderID);

    glDeleteShader(Vertex);
    glDeleteShader(Frag);
}

void RShader::SetAsDefault() 
{
    glUseProgram(ShaderID);
}

void RShader::SetMatrix4(const char* name, const RMatrix4& matrix)
{
    SetAsDefault();
    glUniformMatrix4fv(
        glGetUniformLocation(ShaderID, name), 1, false, fMatrixValue(matrix));
}

void RShader::SetVector2F(const char* name, const RVector2 &vector)
{
    SetAsDefault();
    glUniform2f(glGetUniformLocation(ShaderID, name), vector.X, vector.Y);
}

void RShader::SetUniform3F(const char* name, float x, float y, float z)
{
    SetAsDefault();
    glUniform3f(glGetUniformLocation(ShaderID, name), x, y, z);
}

void RShader::SetUniformColor(const char* name, const RColor4& color)
{
    SetAsDefault();
    glUniform4i(
        glGetUniformLocation(ShaderID, name), color.R, color.G, color.B, color.A);
}
#include "render/Shader.hpp"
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
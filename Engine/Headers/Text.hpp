#pragma once

#include "Export.hpp"
#include "Math/MathUtil.hpp"
#include "Math/Vector2.hpp"
#include "Math/Vector3.hpp"
#include "render/Shader.hpp"
#include <map>
#include <string>

typedef struct FT_FaceRec_*  FT_Face;

struct REQUIEM_API FCharacter 
{
    unsigned int TextureID;
    RVector2 Size;
    RVector2 Bearing;
    unsigned int Advance;
};

class REQUIEM_API RFontFactory
{
public:
    RFontFactory(const char* fontPath);
    std::map<char, FCharacter> Characters;
    void RenderText(RShader& shader, std::string text, BasicVector2 cords, float scale, RVector3 color);
private:
    std::string FontName;
    FT_Face Face;
    unsigned int VAO;
    unsigned int VBO;
};
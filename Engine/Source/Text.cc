#include "Text.hpp"
#include "Math/Matrix4.hpp"
#include "Math/Vector2.hpp"
#include "Math/Vector3.hpp"
#include "NMB/NMB.hpp"
#include "Renderer.hpp"
#include "freetype/freetype.h"
#include "glad/gl.h"
#include <cmath>
#include <iostream>

RFontFactory::RFontFactory(const char* fontPath)
{
    if (FT_New_Face(RRenderer::GetFontLibraryInstance(), fontPath, 0, &Face)) 
    {
        NMB::show("Freetype", "Unable to initialize font", NMB::Icon::ICON_ERROR);
    }
    FT_Set_Pixel_Sizes(Face, 0, 48);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    for (unsigned char c = 0; c < 128; c++)
    {
        if (FT_Load_Char(Face, c, FT_LOAD_RENDER))
        {
            // hopefully replace this with a logging system at some point
            std::cout << "Couldnt load glyph" << std::endl;
            continue;
        }

        unsigned int Tex;
        glGenTextures(1, &Tex);
        glBindTexture(GL_TEXTURE_2D, Tex);
        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_RED,
            Face->glyph->bitmap.width,
            Face->glyph->bitmap.rows,
            0,
            GL_RED,
            GL_UNSIGNED_BYTE,
            Face->glyph->bitmap.buffer
        );
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        FCharacter character = {
            Tex,
            RVector2(Face->glyph->bitmap.width, Face->glyph->bitmap.rows),
            RVector2(Face->glyph->bitmap_left, Face->glyph->bitmap_top),
            static_cast<unsigned int>(Face->glyph->advance.x)
        };
        Characters.insert(std::pair<char, FCharacter>(c, character));
    }
    glBindTexture(GL_TEXTURE_2D, 0);
    FT_Done_Face(Face);

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, NULL, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void RFontFactory::RenderText(REntity& textEntity, std::string text, RVector3 color)
{
    RTransformComponent* transform = textEntity.GetComponent<RTransformComponent>();
    textEntity.ActiveShader->SetUniform3F("textColor", color.X, color.Y, color.Z);
    glActiveTexture(GL_TEXTURE0);
    glBindVertexArray(VAO);

    float AngleAtan = atan2f(transform->Position.X, transform->Position.Y);
    RMatrix4 rotate = RMatrix4::CreateRotationZ(AngleAtan);

    RMatrix4 origin = RMatrix4::CreateTranslation(
        *new RVector3(transform->Position.X, transform->Position.Y, 0.0f));

    std::string::const_iterator c;
    float fCharX = 0.0f;
    for (c = text.begin(); c != text.end(); c++)
    {
        auto it = Characters.find(*c);
        if (it == Characters.end()) continue;
        FCharacter ch = it->second;

        float w = ch.Size.X * transform->Scale.X;
        float h = ch.Size.Y * transform->Scale.X;
        float xRelative = fCharX + ch.Bearing.X * transform->Scale.X;
        float yRelative = (ch.Size.Y - ch.Bearing.Y) * transform->Scale.X;

        float vertices[6][4] = {
            { xRelative,     yRelative + h,   0.0f, 0.0f },            
            { xRelative,     yRelative,       0.0f, 1.0f },
            { xRelative + w, yRelative,       1.0f, 1.0f },
            { xRelative,     yRelative + h,   0.0f, 0.0f },
            { xRelative + w, yRelative,       1.0f, 1.0f },
            { xRelative + w, yRelative + h,   1.0f, 0.0f }           
        };

        glBindTexture(GL_TEXTURE_2D, ch.TextureID);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        fCharX += (ch.Advance >> 6) * transform->Scale.X;

        RMatrix4 scale = RMatrix4::CreateScale(*new RVector3(w, h, 1.0f));
        RMatrix4 translation = RMatrix4::CreateScale(*new RVector3(xRelative, yRelative, 0.0f));

        RMatrix4 model = scale * translation * origin;
        textEntity.ActiveShader->SetMatrix4("model", model);
    }
    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
}
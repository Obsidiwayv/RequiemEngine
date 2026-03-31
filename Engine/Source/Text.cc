#include "Text.hpp"
#include "Math/Vector2.hpp"
#include "NMB/NMB.hpp"
#include "Renderer.hpp"
#include "freetype/freetype.h"
#include "glad/gl.h"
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

void RFontFactory::RenderText(RShader& shader, std::string text, BasicVector2 cords, float scale, RVector3 color)
{
    shader.SetUniform3F("textColor", color.X, color.Y, color.Z);
    glActiveTexture(GL_TEXTURE0);
    glBindVertexArray(VAO);

    std::string::const_iterator c;
    for (c = text.begin(); c != text.end(); c++)
    {
        auto it = Characters.find(*c);
        if (it == Characters.end()) continue;
        FCharacter ch = it->second;

        float fXpos = cords.x + ch.Bearing.X * scale;
        float fYpos = cords.y - (ch.Size.Y - ch.Bearing.Y) * scale;

        float W = ch.Size.X * scale;
        float H = ch.Size.Y * scale;

        float verts[6][4] = {
            { fXpos, fYpos + H, 0.0f, 0.0f },
            { fXpos, fYpos, 0.0f, 1.0f },
            { fXpos + W, fYpos, 1.0f, 1.0f },

            { fXpos, fYpos + H, 0.0f, 0.0f },
            { fXpos + W, fYpos, 1.0f, 1.0f },
            { fXpos + W, fYpos + H, 1.0f, 0.0f }
        };

        glBindTexture(GL_TEXTURE_2D, ch.TextureID);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(verts), verts);

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        cords.x += (ch.Advance >> 6) * scale;
    }
    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
}
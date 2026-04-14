#include "Text.hpp"
#include "Components/TextProperties.hpp"
#include "Math/Matrix4.hpp"
#include "Math/Size.hpp"
#include "Math/Vector2.hpp"
#include "Math/Vector3.hpp"
#include "NMB/NMB.hpp"
#include "Renderer.hpp"
#include "Requiem.hpp"
#include "freetype/freetype.h"
#include "freetype/ftimage.h"
#include "glad/gl.h"
#include <cstdio>
#include <iostream>

RFontFactory::RFontFactory(const char* fontPath)
{
    if (FT_New_Face(RRenderer::GetFontLibraryInstance(), fontPath, 0, &Face)) 
    {
        NMB::show("Freetype", "Unable to initialize font", NMB::Icon::ICON_ERROR);
    }
    FT_Set_Pixel_Sizes(Face, 0, 32);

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

void RFontFactory::RenderText(RTextEntity& textEntity, std::string text, RVector3 color)
{
    RTransformComponent* transform = textEntity.GetComponent<RTransformComponent>();
    RTextProperties* Properties = textEntity.GetComponent<RTextProperties>();

    textEntity.ActiveShader->SetUniform3F("textColor", color.X, color.Y, color.Z);
    glActiveTexture(GL_TEXTURE0);
    glBindVertexArray(VAO);
    
    std::string::const_iterator c;
    float fCharX = transform->Position.X;

    FSize ViewportSize = GetViewportSize();
    RMatrix4 projection = RMatrix4::CreateOrthographic(
        ViewportSize.width, ViewportSize.height, DEFAULT_Z_NEAR, DEFAULT_Z_FAR);

    for (c = text.begin(); c != text.end(); c++)
    {
        auto it = Characters.find(*c);
        if (it == Characters.end()) continue;
        FCharacter ch = it->second;
        
        float w = ch.Size.X * transform->BigScale;
        float h = ch.Size.Y * transform->BigScale;
        
        float xRelative = Properties->Kerning * fCharX + ch.Bearing.X * transform->BigScale;
        float yRelative = transform->Position.Y - (ch.Size.Y - ch.Bearing.Y) * transform->BigScale;
        
        float vertices[6][4] = {
            { xRelative,     yRelative + h,   0.0f, 0.0f },            
            { xRelative,     yRelative,       0.0f, 1.0f },
            { xRelative + w, yRelative,       1.0f, 1.0f },

            { xRelative,     yRelative + h,   0.0f, 0.0f },
            { xRelative + w, yRelative,       1.0f, 1.0f },
            { xRelative + w, yRelative + h,   1.0f, 0.0f } 
        };

        RVector3 TranslationVector(xRelative , yRelative, 0.0f);
        RMatrix4 translation = RMatrix4::CreateTranslation(TranslationVector);

        textEntity.ActiveShader->SetMatrix4("model", translation);
        textEntity.ActiveShader->SetMatrix4("projection", projection);

        glBindTexture(GL_TEXTURE_2D, ch.TextureID);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        fCharX += (ch.Advance >> 6) * transform->BigScale;
    }
    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
}
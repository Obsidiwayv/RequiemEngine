#include "Renderer.hpp"
#include "2d/Scene.hpp"
#include "Requiem.hpp"
#include "glad/gl.h"
#include <string>

static RRenderer* gRenderer = nullptr;

RRenderer::RRenderer() {}

void RRenderer::LoadScene(std::string label) 
{
    for (RScene* lScene : Scenes)
    {
        if (lScene->GetLabel() == label) 
        {
            gRenderer->ActiveScene = lScene;
        }
    }
}

void RRenderer::Check()
{
    if (gRenderer == nullptr) 
    {
        gRenderer = new RRenderer();
    }
}

void RRenderer::EnableOrthographicView()
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0f, 
        gRenderer->Engine->Size.width, 
        gRenderer->Engine->Size.height, 0.0f, 0.0f, 1.0f);
}

RRenderer* RRenderer::Get()
{
    return gRenderer;
}
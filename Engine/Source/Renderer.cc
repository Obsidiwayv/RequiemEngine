#include "Renderer.hpp"
#include "2d/Scene.hpp"
#include <string>

RRenderer* gRenderer = nullptr;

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
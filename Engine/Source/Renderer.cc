#include "Renderer.hpp"
#include "2d/Scene.hpp"
#include "render/Camera.hpp"
#include <string>

static RRenderer* gRenderer = nullptr;
static RCamera* gCamera = nullptr;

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

RRenderer* RRenderer::Get()
{
    return gRenderer;
}

RCamera* RRenderer::GetCameraInstance()
{
    return gCamera;
}

void RRenderer::InitCamera(ECameraType type)
{
    gCamera = new RCamera(type);
}
#include "2d/Scene.hpp"
#include "Renderer.hpp"
#include <string>

RScene::RScene(std::string label) : cLabel(label) {}

void RScene::Create(RScene* scene)
{
    // VERY IMPORTANT, THIS WAS A HEADACE TO FIND
    if (gRenderer == nullptr) 
    {
        gRenderer = new RRenderer();
    }
    gRenderer->Scenes.push_back(scene);
}

std::string RScene::GetLabel()
{
    return cLabel;
}

void RScene::SetLoaded() 
{
    bLoaded = true;
}

void RScene::LoadResources() 
{
    SetLoaded();
}

// VIRTUAL FUNCTIONS

void RScene::Render() {}

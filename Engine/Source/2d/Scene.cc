#include "2d/Scene.hpp"
#include "Renderer.hpp"
#include <string>

RScene::RScene(std::string label) : cLabel(label) {}

void RScene::Create(RScene scene)
{
    gRenderer->Scenes->push_back(&scene);
}

std::string RScene::GetLabel()
{
    return cLabel;
}

void RScene::SetLoaded() 
{
    bLoaded = true;
}

// VIRTUAL FUNCTIONS

void RScene::Render() {}

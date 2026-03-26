#include "2d/Scene.hpp"
#include "Renderer.hpp"
#include <string>

RScene::RScene(std::string label) : cLabel(label) {}

void RScene::Create(RScene* scene)
{
    // VERY IMPORTANT, THIS WAS A HEADACE TO FIND
    RRenderer::Check();
    gRenderer->Scenes.push_back(scene);
}

void RScene::PushNode(RNode node)
{
    Nodes.push_back(node);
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

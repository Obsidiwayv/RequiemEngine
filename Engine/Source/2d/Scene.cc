#include "2d/Scene.hpp"
#include "Renderer.hpp"
#include <string>

RScene::RScene(std::string label) : cLabel(label) {}

void RScene::Load(std::string label)
{
    RRenderer::Get()->LoadScene(label);
}

void RScene::Create(RScene* scene)
{
    // VERY IMPORTANT, THIS WAS A HEADACE TO FIND
    RRenderer::Check();
    RRenderer::Get()->Scenes.push_back(scene);
}

void RScene::Add(REntity& ent)
{
    Entities.push_back(ent);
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

void RScene::LoadResources() {};
void RScene::Render() {}

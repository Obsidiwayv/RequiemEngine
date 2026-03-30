#pragma once

#include "ECS/Entity.hpp"
#include "Export.hpp"
#include <string>
#include <vector>

struct REQUIEM_API FSceneInfo 
{
    int ActiveObjects;
    int InActiveObjects;
};

class REQUIEM_API RScene 
{
public:
    RScene(std::string label);

    static void Create(RScene* scene);
    static void Load(std::string label);
    void SetLoaded();
    void Add(REntity& ent);
    virtual void LoadResources();
    virtual void Render();

    std::string GetLabel();

    FSceneInfo sData;
    std::vector<REntity> Entities;
    bool bLoaded = false;
private:
    std::string cLabel{};
};
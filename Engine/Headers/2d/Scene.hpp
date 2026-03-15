#pragma once

#include "Export.hpp"
#include <string>

struct FSceneInfo 
{
    int ActiveObjects;
};

class REQUIEM_API RScene 
{
public:
    RScene(std::string label);

    static void Create(RScene scene);
    void SetLoaded();
    void LoadResources();
    virtual void Render();

    std::string GetLabel();


    FSceneInfo sData;
    bool bLoaded;
private:
    std::string cLabel{};
};
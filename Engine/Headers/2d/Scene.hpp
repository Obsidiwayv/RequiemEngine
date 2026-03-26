#pragma once

#include "Export.hpp"
#include <string>
#include <vector>
#include "Node.hpp"

struct FSceneInfo 
{
    int ActiveObjects;
};

class REQUIEM_API RScene 
{
public:
    RScene(std::string label);

    static void Create(RScene* scene);
    void PushNode(RNode node);
    void SetLoaded();
    void LoadResources();
    virtual void Render() = 0;

    std::string GetLabel();


    FSceneInfo sData;
    std::vector<RNode> Nodes;
    bool bLoaded = false;
private:
    std::string cLabel{};
};
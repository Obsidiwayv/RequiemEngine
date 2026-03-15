#pragma once

#include "Export.hpp"
#include <string>
#include <vector>

class RRenderer;
class RScene;

static RRenderer* gRenderer = nullptr;

class REQUIEM_API RRenderer 
{
public:
    RRenderer();
    /// Set the current scene, provided a label matches
    ///
    /// CAN return a null pointer
    void GetScene(std::string label);

    // A vector of scenes
    std::vector<RScene*>* Scenes;

    /// Currently active scene
    RScene* ActiveScene;

    // Frame time limit to calcute deltatime
    float FrameTimeLimit = 60.0;

    // Current FPS
    float FramesPerSecond = 0;
};
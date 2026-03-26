#pragma once

#include "Export.hpp"
#include <string>
#include <vector>

class RRenderer;
class RScene;

struct GLFWwindow;

extern RRenderer* gRenderer;

class REQUIEM_API RRenderer 
{
public:
    RRenderer();
    /// Set the current scene, provided a label matches
    ///
    /// CAN return a null pointer
    void LoadScene(std::string label);
    /// Will check if the renderer is a null pointer
    /// if it is, then it will make a new renderer instance
    static void Check();

    // A vector of scenes
    std::vector<RScene*> Scenes;

    /// Currently active scene
    RScene* ActiveScene = nullptr;

    GLFWwindow* Window = nullptr;

    // Frame time limit to calcute fDeltaTime
    float FrameTimeLimit = 60.0;

    // Delta time calculated w/FrameTimeLimit
    float fDeltaTime = 0;
};
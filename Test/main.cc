#include "2d/Scene.hpp"
#include <Renderer.hpp>
#include <Requiem.hpp>
#include <Windows.h>
#include <winbase.h>

class TTestScene : public RScene
{
public:
    TTestScene() : RScene("first") {};

    void Render() override
    {}
};

int WINAPI WinMain(
    HINSTANCE hInstance, 
    HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) 
{
    RGameWindow window {
        .Size = {1200, 800},
        .WindowTitle = "ElementTD"
    };
    
    RScene::Create(*new TTestScene());

    return window.InitWindow();
}
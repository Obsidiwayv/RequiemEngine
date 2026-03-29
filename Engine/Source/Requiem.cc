#include "Timing.hpp"
#include "glad/gl.h"
#include "Requiem.hpp"
#include "Renderer.hpp"
#include "2d/Scene.hpp"
#include <GLFW/glfw3.h>
#include <functional>
#include <winsock.h>

int RGameWindow::InitWindow() 
{
    GLFWwindow* Window;

    if (!glfwInit()) return -1;

    Window = glfwCreateWindow(
        Size.width,
        Size.height, 
        WindowTitle, NULL, NULL);
    
    if (!Window) 
    {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(Window);
    gladLoadGL(glfwGetProcAddress);
    glfwSwapInterval(1);

    RRenderer::Check();
    RRenderer::Get()->Window = Window;
    RRenderer::Get()->Engine = this;

    while (!glfwWindowShouldClose(Window))
    {
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        RTiming::UpdateDelta();

        if (RRenderer::Get() && RRenderer::Get()->ActiveScene != nullptr) 
        {
            if (!RRenderer::Get()->ActiveScene->bLoaded) RRenderer::Get()->ActiveScene->LoadResources();
            RRenderer::Get()->ActiveScene->Render();
        }

        glfwSwapBuffers(Window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

void UseInput(std::function<void(int)> callback)
{}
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
    gRenderer->Window = Window;

    while (!glfwWindowShouldClose(Window))
    {
        glClear(GL_COLOR_BUFFER_BIT);

        RTiming::UpdateDelta();

        if (gRenderer && gRenderer->ActiveScene != nullptr) 
        {
            // Rendering before loading is important
            gRenderer->ActiveScene->Render();
            if (!gRenderer->ActiveScene->bLoaded) gRenderer->ActiveScene->LoadResources();
        }

        glfwSwapBuffers(Window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

void UseInput(std::function<void(int)> callback)
{}
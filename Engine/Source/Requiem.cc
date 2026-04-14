#include "ECS/Entity.hpp"
#include "Math/Matrix4.hpp"
#include "Math/Size.hpp"
#include "Timing.hpp"
#include "glad/gl.h"
#include "Requiem.hpp"
#include "Renderer.hpp"
#include "2d/Scene.hpp"
#include "NMB/NMB.hpp"
#include "render/Camera.hpp"
#include <GLFW/glfw3.h>
#include <functional>

FSize ViewportSize { 0, 0 };

FSize GetViewportSize()
{
    return ViewportSize;
}

void UseSizeCallback(GLFWwindow* window, int w, int h)
{
    ViewportSize.width = w;
    ViewportSize.height = h;
    glViewport(0, 0, w, h);
}

int RGameWindow::InitWindow() 
{
    GLFWwindow* Window;

    if (!glfwInit()) return -1;

    Window = glfwCreateWindow(
        Size.width,
        Size.height, 
        WindowTitle, NULL, NULL);
    ViewportSize = Size;
    
    if (!Window) 
    {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(Window);
    gladLoadGL(glfwGetProcAddress);
    glfwSetFramebufferSizeCallback(Window, UseSizeCallback);
    glfwSwapInterval(1);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    RRenderer::Check();
    RRenderer::Get()->Window = Window;
    RRenderer::Get()->Engine = this;

    if (RRenderer::InitFreetype()) 
    {
        NMB::show("Freetype Error", "Unable to initialize Freetype", NMB::ICON_ERROR);
        return -1;
    }

    while (!glfwWindowShouldClose(Window))
    {
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        RTiming::UpdateDelta();
        
        if (RRenderer::Get() && RRenderer::Get()->ActiveScene != nullptr) 
        {
            RMatrix4 projection = RMatrix4::CreateOrthographic(ViewportSize.width, ViewportSize.height, DEFAULT_Z_NEAR, DEFAULT_Z_FAR);

            if (!RRenderer::Get()->ActiveScene->bLoaded) RRenderer::Get()->ActiveScene->LoadResources();

            if (RRenderer::GetCameraInstance() != nullptr)
            {
                RMatrix4 view = RRenderer::GetCameraInstance()->GetViewMatrix();
                for (REntity& ent : RRenderer::Get()->ActiveScene->Entities)
                {
                    if (ent.ActiveShader == nullptr) continue;

                    RMatrix4 ModelMatrix;
                    if (!ent.GetMatrixModel(ModelMatrix)) continue;

                    ent.ActiveShader->SetAsDefault();
                    ent.ActiveShader->SetMatrix4("projection", projection);

                    if (ent.UsesModel())
                    {
                        ent.ActiveShader->SetMatrix4("view", view);
                        ent.ActiveShader->SetMatrix4("model", ModelMatrix);
                    }

                    // Could be a camera, or text
                    if (ent.Geometry != nullptr) 
                    {
                        ent.Draw();
                    }
                }
            }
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
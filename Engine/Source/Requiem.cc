#include "ECS/Entity.hpp"
#include "Math/Matrix4.hpp"
#include "Timing.hpp"
#include "glad/gl.h"
#include "Requiem.hpp"
#include "Renderer.hpp"
#include "2d/Scene.hpp"
#include "render/Camera.hpp"
#include <GLFW/glfw3.h>
#include <functional>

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
            RMatrix4 projection = RMatrix4::CreateOrthographic(Size.width, Size.height, -100.0f, 100.f);

            if (!RRenderer::Get()->ActiveScene->bLoaded) RRenderer::Get()->ActiveScene->LoadResources();

            if (RRenderer::GetCameraInstance() != nullptr)
            {
                RMatrix4 view = RRenderer::GetCameraInstance()->GetViewMatrix();
                for (REntity& ent : RRenderer::Get()->ActiveScene->Entities)
                {
                    if (ent.ActiveShader == nullptr) continue;

                    RMatrix4 ModelMatrix;
                    if (!ent.GetMatrixModel(ModelMatrix)) 
                    {
                        continue;
                    };

                    ent.ActiveShader->SetAsDefault();
                    ent.ActiveShader->SetMatrix4("view", view);
                    ent.ActiveShader->SetMatrix4("projection", projection);

                    ent.ActiveShader->SetMatrix4("model", ModelMatrix);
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
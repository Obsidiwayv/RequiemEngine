#include "glad/gl.h"
#include "Window.hpp"
#include "GLFW/glfw3.h"

void RGameWindow::InitWindow() 
{
    if (!glfwInit()) return;
    Window = glfwCreateWindow(
        Size.width, 
        Size.height, 
        WindowTitle, NULL, NULL);
    
    if (!Window) 
    {
        glfwTerminate();
        return;
    }

    glfwMakeContextCurrent(Window);

    while (!glfwWindowShouldClose(Window))
    {
        glClear(GL_COLOR_BUFFER_BIT);
        glfwSwapBuffers(Window);
        glfwPollEvents();
    }

    glfwTerminate();
}
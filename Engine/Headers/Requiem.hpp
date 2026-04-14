#pragma once

#include "Export.hpp"
#include "Math/Size.hpp"
#include <functional>

struct GLFWwindow;

#define DEFAULT_Z_NEAR -100.0f
#define DEFAULT_Z_FAR 100.0f

class REQUIEM_API RGameWindow {
    public:
        int InitWindow();
        /// Wrapper around glfwSetKeyCallback
        void UseInput(std::function<void(int)> callback);

        FSize Size;
        const char* WindowTitle;
};

FSize REQUIEM_API GetViewportSize();
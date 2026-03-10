#pragma once

#include "Export.hpp"
#include "GLFW/glfw3.h"
#include "Math/Size.hpp"

class RE_EXPORT RGameWindow {
    public:
        void InitWindow();

        FSize Size;
        const char* WindowTitle;
    private:
        GLFWwindow* Window;
};
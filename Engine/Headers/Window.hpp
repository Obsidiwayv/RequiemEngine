#pragma once

#include "Export.hpp"
#include "Math/Size.hpp"

struct GLFWwindow;

class REQUIEM_API RGameWindow {
    public:
        void InitWindow();

        FSize Size;
        const char* WindowTitle;
    private:
        GLFWwindow* Window;
};
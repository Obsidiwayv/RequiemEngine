#pragma once

#include "Export.hpp"
#include "Math/Size.hpp"
#include "render/Camera.hpp"
#include <functional>

class REQUIEM_API RGameWindow {
    public:
        int InitWindow();
        /// Wrapper around glfwSetKeyCallback
        void UseInput(std::function<void(int)> callback);

        FSize Size;
        const char* WindowTitle;
};
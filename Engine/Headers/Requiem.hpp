#pragma once

#include "Export.hpp"
#include "Math/Size.hpp"

class REQUIEM_API RGameWindow {
    public:
        int InitWindow();

        FSize Size;
        const char* WindowTitle;
};
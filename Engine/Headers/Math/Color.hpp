#pragma once

#include "Export.hpp"

struct REQUIEM_API RColor3
{
    int R;
    int G;
    int B;
};

struct REQUIEM_API RColor4
{
    int R;
    int G;
    int B;
    int A;
};


// Useful for debugging colors and whatnot
inline REQUIEM_API long ConvertColor(RColor3 color)
{
    return ((color.R & 0xff) << 24)
         + ((color.G & 0xff) << 16) 
         + ((color.B & 0xff) << 8);
};
 
inline REQUIEM_API long ConvertColor(RColor4 color)
{
    return ConvertColor(RColor3 { color.R, color.G, color.B }) 
        + (color.A & 0xff);
}
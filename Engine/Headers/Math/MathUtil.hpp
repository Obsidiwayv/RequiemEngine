#pragma once

#include "Export.hpp"

#define PI_OVER_2 1.57079633

#define PI 0.01745329251994329576923690768489

struct REQUIEM_API BasicVector2 
{
    float x;
    float y;
};

// https://en.wikipedia.org/wiki/Fast_inverse_square_root
inline REQUIEM_API float Rsqrt(float num)
{
    long I;
    float X2, Y;
    const float fThreeHalfs = 1.5;

    X2 = num * 0.5f;
    Y = num;
    I = *(long*) &Y;
    I = 0x5f3759df - (I >> 1);
    Y = *(float*) &I;
    Y = Y * (fThreeHalfs - (X2 * Y * Y));

    return Y;
}

/** based on this example https://codepen.io/Yassine_Zanina/pen/yQmbZW */
inline REQUIEM_API BasicVector2 Parallax(float x, float y, float modifier, float yModifier = 0) 
{
    return BasicVector2(
        (x * -1 / modifier),
        (y * -1 / modifier + yModifier));
}


inline REQUIEM_API float Radians(float deg) 
{
    return deg * PI;
}
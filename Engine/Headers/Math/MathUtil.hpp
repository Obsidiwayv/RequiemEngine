#pragma once

#include "Export.hpp"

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
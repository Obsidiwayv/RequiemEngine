#pragma once

#include "Export.hpp"
#include "Math/Vector2.hpp"

class REQUIEM_API R2DCamera
{
public:
    RVector2* Position = new RVector2(0.0f, 0.0f);
    RVector2 Up = RequiemVector::UnitY2;
    RVector2 Right = RequiemVector::UnitX2;
};
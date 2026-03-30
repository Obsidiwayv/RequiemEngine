#pragma once

#include "Export.hpp"
#include "Math/Matrix4.hpp"

class REQUIEM_API RQuaternion
{
public:
    float X;
    float Y;
    float Z;
    float W;

    RQuaternion() : X(0.0f), Y(0.0f), Z(0.0f), W(0.0f)
    {}

    static RQuaternion CreateRotationFromMatrix(const RMatrix4, RQuaternion* in);
};
#pragma once

#include "ECS/Component.hpp"
#include "Export.hpp"
#include "Math/Vector3.hpp"

class REQUIEM_API RTransformComponent : public RComponent
{
public:
    RVector3 Position;
    RVector3 Rotation;
    RVector3 Scale;

    float BigScale = 0.0f;

    RTransformComponent();

    /** Only useful in 2D */
    void SetZLayer(float layer);
};
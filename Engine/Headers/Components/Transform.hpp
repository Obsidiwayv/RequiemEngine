#pragma once

#include "ECS/Component.hpp"
#include "Export.hpp"
#include "Math/Vector2.hpp"

class REQUIEM_API ECS_Transform : public RComponent
{
public:
    RVector2 Position;
    RVector2 Rotation;
    RVector2 Scale;
};
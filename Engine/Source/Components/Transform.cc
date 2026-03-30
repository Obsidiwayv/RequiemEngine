#include "Components/Transform.hpp"
#include "Math/Vector3.hpp"

ECS_Transform::ECS_Transform() : 
    Position(RVector3(0.0f, 0.0f, 0.0f)),
    Rotation(RVector3(0.0f, 0.0f, 0.0f)),
    Scale(RVector3(1.0f, 1.0f, 1.0f)) 
{}
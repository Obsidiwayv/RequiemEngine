#include "Components/Transform.hpp"
#include "Math/Vector3.hpp"

RTransformComponent::RTransformComponent() : 
    Position(RVector3(0.0f, 0.0f, 0.0f)),
    Rotation(RVector3(0.0f, 0.0f, 0.0f)),
    // ??????????????????????? i dont know why this is happening
    Scale(RVector3(250.0f, 250.0f, 1.0f)) 
{}

void RTransformComponent::SetZLayer(float layer)
{
    Position = RVector3(Position.X, Position.Y, layer);
}
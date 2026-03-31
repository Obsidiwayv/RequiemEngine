#include "render/Camera.hpp"
#include "Math/MathUtil.hpp"
#include "Math/Matrix4.hpp"
#include "Math/Vector3.hpp"
#include "Renderer.hpp"
#include <cmath>

RCamera::RCamera(ECameraType type) : 
    CameraType(type), Fov(90.0f), 
    Pitch(0.0f), Yaw(-90.0f),
    // Orthographic fix
    Position(0.0f, 0.0f, -3.0f),
    AxisX(1.0f, 0.0f, 0.0f),
    AxisY(0.0f, 1.0f, 0.0f),
    AxisZ(0.0f, 0.0f, 1.0f)
{}

RMatrix4 RCamera::GetViewMatrix()
{
    return RMatrix4::Lookat(Position, Position - AxisZ, AxisY);
}

void RCamera::ProcessMouseMovement(float xOffset, float yOffset)
{
    xOffset *= Sensitivity;
    yOffset *= Sensitivity;

    // only enabled on a 3d camera
    if (CameraType == ECameraType::PERSPECTIVE_CAMERA)
    {
        Yaw += xOffset;
        Pitch += yOffset;
        
        float fConstraint = 89.0f;
        if (Pitch > fConstraint) Pitch = fConstraint;
        if (Pitch < -fConstraint) Pitch = -fConstraint;
    }
    if (CameraType == ECameraType::ORTHOGRAPHIC_CAMERA)
    {
        Position.X -= AxisX.X * xOffset;
        Position.Y -= AxisX.Y * xOffset;
        Position.X += AxisY.X * yOffset;
        Position.Y += AxisY.Y * yOffset;
    }

    UpdateVectors(); // useless
}

void RCamera::UpdateVectors() 
{
    if (CameraType == ECameraType::PERSPECTIVE_CAMERA)
    {
        RVector3 front(0.0f, 0.0f, 0.0f);
        front.X = cos(Radians(Yaw)) * cos(Radians(Pitch));
        front.Y = sin(Radians(Pitch));
        front.Z = sin(Radians(Yaw)) * cos(Radians(Pitch));
        AxisZ = RVector3::Normalize(front);

        
        AxisX = RVector3::Normalize(RVector3::Cross(AxisZ, AxisY));
        AxisY = RVector3::Normalize(RVector3::Cross(AxisX, AxisZ));
    }
}
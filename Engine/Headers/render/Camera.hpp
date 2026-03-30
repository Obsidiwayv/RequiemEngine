#pragma once

#include "Export.hpp"
#include "Math/Matrix4.hpp"
#include "Math/Vector3.hpp"

enum ECameraType 
{
    PERSPECTIVE_CAMERA,
    ORTHOGRAPHIC_CAMERA
};

class REQUIEM_API RCamera
{
public:
    RVector3 Position;

    /** Left-Right */
    RVector3 AxisX;
    /** Up-Down */
    RVector3 AxisY;
    /** Front-Back */
    RVector3 AxisZ;

    float Pitch;
    float Yaw;
    float Fov;

    float Sensitivity = 0.1f;
    float Speed = 2.0f;

    ECameraType CameraType;

    RCamera(ECameraType type);

    void ProcessMouseMovement(float xOffset, float yOffset);
    RMatrix4 GetViewMatrix();
private:
    void UpdateVectors();
};
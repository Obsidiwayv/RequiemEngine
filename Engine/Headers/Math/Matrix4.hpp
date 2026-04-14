#pragma once

#include "Export.hpp"
#include "Vector3.hpp"
#include <cmath>
#include <cstring>

#define REQUIEM_MATRIX4_SIZE 16

class REQUIEM_API RMatrix4 
{
public:
    float Elements[REQUIEM_MATRIX4_SIZE];

    RMatrix4()
    {
        memset(Elements, 0, sizeof(Elements));
        Elements[0] = 1;
        Elements[5] = 1;
        Elements[10] = 1;
        Elements[15] = 1;
    }

    inline RMatrix4 operator+(const RMatrix4& matrix)
    {
        RMatrix4 res;
        res.Elements[0] = Elements[0] + matrix.Elements[0];
        res.Elements[1] = Elements[1] + matrix.Elements[1];
        res.Elements[2] = Elements[2] + matrix.Elements[2];
        res.Elements[3] = Elements[3] + matrix.Elements[3];
        res.Elements[4] = Elements[4] + matrix.Elements[4];
        res.Elements[5] = Elements[5] + matrix.Elements[5];
        res.Elements[6] = Elements[6] + matrix.Elements[6];
        res.Elements[7] = Elements[7] + matrix.Elements[7];
        res.Elements[8] = Elements[8] + matrix.Elements[8];
        res.Elements[9] = Elements[9] + matrix.Elements[9];
        res.Elements[10] = Elements[10] + matrix.Elements[10];
        res.Elements[11] = Elements[11] + matrix.Elements[11];
        res.Elements[12] = Elements[12] + matrix.Elements[12];
        res.Elements[13] = Elements[13] + matrix.Elements[13];
        res.Elements[14] = Elements[14] + matrix.Elements[14];
        res.Elements[15] = Elements[15] + matrix.Elements[15];
        return res;
    }

    inline RMatrix4 operator-(const RMatrix4& matrix)
    {
        RMatrix4 res;
        res.Elements[0] = Elements[0] - matrix.Elements[0];
        res.Elements[1] = Elements[1] - matrix.Elements[1];
        res.Elements[2] = Elements[2] - matrix.Elements[2];
        res.Elements[3] = Elements[3] - matrix.Elements[3];
        res.Elements[4] = Elements[4] - matrix.Elements[4];
        res.Elements[5] = Elements[5] - matrix.Elements[5];
        res.Elements[6] = Elements[6] - matrix.Elements[6];
        res.Elements[7] = Elements[7] - matrix.Elements[7];
        res.Elements[8] = Elements[8] - matrix.Elements[8];
        res.Elements[9] = Elements[9] - matrix.Elements[9];
        res.Elements[10] = Elements[10] - matrix.Elements[10];
        res.Elements[11] = Elements[11] - matrix.Elements[11];
        res.Elements[12] = Elements[12] - matrix.Elements[12];
        res.Elements[13] = Elements[13] - matrix.Elements[13];
        res.Elements[14] = Elements[14] - matrix.Elements[14];
        res.Elements[15] = Elements[15] - matrix.Elements[15];
        return res;
    }

    inline RMatrix4 operator*(const RMatrix4& matrix)
    {
        RMatrix4 res;
        res.Elements[0] = Elements[0] * matrix.Elements[0] + Elements[4] * matrix.Elements[1] + Elements[8] * matrix.Elements[2] + Elements[12] * matrix.Elements[3];
        res.Elements[1] = Elements[1] * matrix.Elements[0] + Elements[5] * matrix.Elements[1] + Elements[9] * matrix.Elements[2] + Elements[13] * matrix.Elements[3];
        res.Elements[2] = Elements[2] * matrix.Elements[0] + Elements[6] * matrix.Elements[1] + Elements[10] * matrix.Elements[2] + Elements[14] * matrix.Elements[3];
        res.Elements[3] = Elements[3] * matrix.Elements[0] + Elements[7] * matrix.Elements[1] + Elements[11] * matrix.Elements[2] + Elements[15] * matrix.Elements[3];
        
        res.Elements[4] = Elements[0] * matrix.Elements[4] + Elements[4] * matrix.Elements[5] + Elements[8] * matrix.Elements[6] + Elements[12] * matrix.Elements[7];
        res.Elements[5] = Elements[1] * matrix.Elements[4] + Elements[5] * matrix.Elements[5] + Elements[9] * matrix.Elements[6] + Elements[13] * matrix.Elements[7];
        res.Elements[6] = Elements[2] * matrix.Elements[4] + Elements[6] * matrix.Elements[5] + Elements[10] * matrix.Elements[6] + Elements[14] * matrix.Elements[7];
        res.Elements[7] = Elements[3] * matrix.Elements[4] + Elements[7] * matrix.Elements[5] + Elements[11] * matrix.Elements[6] + Elements[15] * matrix.Elements[7];
        
        res.Elements[8] = Elements[0] * matrix.Elements[8] + Elements[4] * matrix.Elements[9] + Elements[8] * matrix.Elements[10] + Elements[12] * matrix.Elements[11];
        res.Elements[9] = Elements[1] * matrix.Elements[8] + Elements[5] * matrix.Elements[9] + Elements[9] * matrix.Elements[10] + Elements[13] * matrix.Elements[11];
        res.Elements[10] = Elements[2] * matrix.Elements[8] + Elements[6] * matrix.Elements[9] + Elements[10] * matrix.Elements[10] + Elements[14] * matrix.Elements[11];
        res.Elements[11] = Elements[3] * matrix.Elements[8] + Elements[7] * matrix.Elements[9] + Elements[11] * matrix.Elements[10] + Elements[15] * matrix.Elements[11];
        
        res.Elements[12] = Elements[0] * matrix.Elements[12] + Elements[4] * matrix.Elements[13] + Elements[8] * matrix.Elements[14] + Elements[12] * matrix.Elements[15];
        res.Elements[13] = Elements[1] * matrix.Elements[12] + Elements[5] * matrix.Elements[13] + Elements[9] * matrix.Elements[14] + Elements[13] * matrix.Elements[15];
        res.Elements[14] = Elements[2] * matrix.Elements[12] + Elements[6] * matrix.Elements[13] + Elements[10] * matrix.Elements[14] + Elements[14] * matrix.Elements[15];
        res.Elements[15] = Elements[3] * matrix.Elements[12] + Elements[7] * matrix.Elements[13] + Elements[11] * matrix.Elements[14] + Elements[15] * matrix.Elements[15];
        return res;
    }

    inline static RMatrix4 CreateRotationX(float angle) 
    {

        RMatrix4 matrix = RMatrix4();
        matrix.Elements[5] = std::cos(-angle);
        matrix.Elements[6] = std::sin(-angle);
        matrix.Elements[9] = -std::sin(-angle);
        matrix.Elements[10] = std::cos(-angle);
        return matrix;
    }

    inline static RMatrix4 CreateRotationY(float angle) 
    {
        RMatrix4 matrix = RMatrix4();
        matrix.Elements[0] = std::cos(-angle);
        matrix.Elements[2] = -std::sin(-angle);
        matrix.Elements[8] = std::sin(-angle);
        matrix.Elements[10] = std::cos(-angle);
        return matrix;
    }

    inline static RMatrix4 CreateRotationZ(float angle) 
    {
        RMatrix4 matrix = RMatrix4();
        matrix.Elements[0] = std::cos(-angle);
        matrix.Elements[1] = std::sin(-angle);
        matrix.Elements[4] = -std::sin(-angle);
        matrix.Elements[5] = std::cos(-angle);
        return matrix;
    }

    inline static RMatrix4 CreateTranslation(RVector3& translation)
    {
        RMatrix4 matrix = RMatrix4();
            matrix.Elements[12] = translation.X;
            matrix.Elements[13] = translation.Y;
            matrix.Elements[14] = translation.Z;
        return matrix;
    }

    inline static RMatrix4 CreateTranslation(RMatrix4& matrix, RVector3& translation)
    {
        matrix.Elements[12] = translation.X;
        matrix.Elements[13] = translation.Y;
        matrix.Elements[14] = translation.Z;
        return matrix;
    }

    inline static RMatrix4 CreateScale(RVector3& scale)
    {
        RMatrix4 matrix = RMatrix4();
            matrix.Elements[0] = scale.X;
            matrix.Elements[5] = scale.Y;
            matrix.Elements[10] = scale.Z;
        return matrix;
    }

    inline static RMatrix4 CreateScale(RMatrix4& matrix, RVector3& scale) 
    {
        matrix.Elements[0] = scale.X;
        matrix.Elements[5] = scale.Y;
        matrix.Elements[10] = scale.Z;
        return matrix;
    }

    inline static RMatrix4 Lookat(RVector3& eye, const RVector3& target, RVector3& upDirection)
    {
        RVector3 forward = eye - target;
        forward = forward.Normalize();

        RVector3 left = upDirection.Cross(forward);
        left = left.Normalize();

        RVector3 up = forward.Cross(left);

        RMatrix4 matrix;

        matrix.Elements[0] = left.X;
        matrix.Elements[4] = left.Y;
        matrix.Elements[8] = left.Z;
        matrix.Elements[1] = up.X;
        matrix.Elements[5] = up.Y;
        matrix.Elements[9] = up.Z;
        matrix.Elements[2] = forward.X;
        matrix.Elements[6] = forward.Y;
        matrix.Elements[10] = forward.Z;

        matrix.Elements[12] = -left.X * eye.X - left.Y * eye.Y - left.Z * eye.Z;
        matrix.Elements[13] = -up.X * eye.X - up.Y * eye.Y - up.Z * eye.Z;
        matrix.Elements[14] = -forward.X * eye.X - forward.Y * eye.Y - forward.Z * eye.Z;
        
        return matrix;
    }

    // you saved me a lot of pain cocos-2d

    inline static RMatrix4 CreateOrthographic(float width, float height, float zNear, float zFar)
    {
        float halfWidth = width / 2.0f;
        float halfHeight = height / 2.0f;
        return CreateOrthographicOffCenter(-halfWidth, halfWidth, 
            -halfHeight, halfHeight, zNear, zFar);
    }

    /** Creates an off-center orthographic view of a matrix */
    inline static RMatrix4 CreateOrthographicOffCenter(float left, float right, 
        float bottom, float top, float zNear, float zFar)
    {
        RMatrix4 in;
        in.Elements[0] = 2 / (right - left);
        in.Elements[5] = 2 / (top - bottom);
        in.Elements[10] = 2 / (zNear - zFar);
        in.Elements[12] = (left + right) / (left - right);
        in.Elements[13] = (top + bottom) / (bottom - top);
        in.Elements[14] = (zNear + zFar) / (zNear - zFar);
        in.Elements[15] = 1;
        return in;
    }
};

// Basically it just returns the value but as a float pointer
inline const float* fMatrixValue(const RMatrix4& matrix)
{
    return matrix.Elements;
}
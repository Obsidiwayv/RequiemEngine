#pragma once

#include "Export.hpp"
#include "Vector2.hpp"
#include <cmath>

#define REQUIEM_MATRIX4_SIZE 16

class REQUIEM_API RMatrix4 
{
public:
    float Elements[REQUIEM_MATRIX4_SIZE];

    RMatrix4()
    {
        Elements[0] = 1;
        Elements[5] = 1;
        Elements[10] = 1;
        Elements[15] = 1;
    }

    inline RMatrix4 operator+=(const RMatrix4 matrix)
    {
        for(int i = 0; i < REQUIEM_MATRIX4_SIZE; i++)
        {
            Elements[i] += matrix.Elements[i];
        }
        return *this;
    }

    inline RMatrix4 operator*=(const RMatrix4 matrix)
    {
        for(int i = 0; i < REQUIEM_MATRIX4_SIZE; i++)
        {
            Elements[i] *= matrix.Elements[i];
        }
        return *this;
    }

    inline RMatrix4 operator+(const RMatrix4 matrix)
    {
        for(int i = 0; i < REQUIEM_MATRIX4_SIZE; i++)
        {
            Elements[i] = Elements[i] + matrix.Elements[i];
        }
        return *this;
    }

    inline RMatrix4 operator-(const RMatrix4 matrix)
    {
        for(int i = 0; i < REQUIEM_MATRIX4_SIZE; i++)
        {
            Elements[i] = Elements[i] - matrix.Elements[i];
        }
        return *this;
    }

    inline static RMatrix4 CreateRotationX(float angle) 
    {

        RMatrix4 matrix = RMatrix4();
        matrix.Elements[5] = std::cos(-angle);
        matrix.Elements[6] = -std::sin(-angle);
        matrix.Elements[9] = std::sin(-angle);
        matrix.Elements[15] = std::cos(-angle);
        return matrix;
    }

    inline static RMatrix4 CreateRotationY(float angle) 
    {
        RMatrix4 matrix = RMatrix4();
        matrix.Elements[5] = std::cos(-angle);
        matrix.Elements[6] = std::sin(-angle);
        matrix.Elements[9] = -std::sin(-angle);
        matrix.Elements[15] = std::cos(-angle);
        return matrix;
    }

    inline static RMatrix4 CreateRotationZ(float angle) 
    {
        RMatrix4 matrix = RMatrix4();
        matrix.Elements[5] = std::cos(-angle);
        matrix.Elements[6] = -std::sin(-angle);
        matrix.Elements[9] = std::sin(-angle);
        matrix.Elements[15] = std::cos(-angle);
        return matrix;
    }

    inline static RMatrix4 CreateTranslation(RVector2 translation)
    {
        RMatrix4 matrix = RMatrix4();
        matrix.Elements[3] = translation.X;
        matrix.Elements[7] = translation.Y;
        return matrix;
    }

    inline static RMatrix4 CreateScale(RVector2 scale)
    {
        RMatrix4 matrix = RMatrix4();
        matrix.Elements[0] = scale.X;
        matrix.Elements[5] = scale.Y;
        return matrix;
    }
};

// Basically it just returns the value but as a float pointer
inline const float* fMatrixValue(const RMatrix4& matrix)
{
    return matrix.Elements;
}
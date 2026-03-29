#pragma once

#include "Export.hpp"
#include "MathUtil.hpp"

class REQUIEM_API RVector2
{
public:
    float X;
    float Y;

    RVector2(float x, float y) 
    {
        X = x;
        Y = y;
    };

    inline RVector2 operator=(const RVector2& val) 
    {
        X = val.X;
        Y = val.Y;
        return *this;
    };

    inline RVector2 operator*(const RVector2& val)
    {
        X = val.X * X;
        Y = val.Y * Y;
        return *this;
    }

    inline RVector2 operator+(const RVector2& val)
    {
        X = val.X + X;
        Y = val.Y + Y;
        return *this;
    }

    inline RVector2 operator+=(const RVector2& val)
    {
        X += val.X;
        Y += val.Y;
        return *this;
    }

    inline RVector2 operator-=(const RVector2& val)
    {
        X -= val.X;
        Y -= val.Y;
        return *this;
    }

    inline bool operator<(const RVector2& val)
    {
        if (X == val.X) return Y < val.Y;
        return X < val.X;
    }

    inline bool operator>(const RVector2& val)
    {
        if (X == val.X) return Y > val.Y;
        return X > val.X;
    }

    inline float GetLength()
    {
        // Quake moment
        return Rsqrt(X * X + Y * Y);
    }

    inline float GetDistance(RVector2& vec)
    {
        float VecY = vec.Y - Y;
        float VecX = vec.X - X;
        return Rsqrt(VecX * VecX + VecY * VecY);
    }

    inline void Normalize()
    {
        float fLength = X * X + Y * Y;
        if (fLength == 1.0f) return;

        fLength = Rsqrt(fLength);
        fLength = 1.0f / fLength;

        X *= fLength;
        Y *= fLength;
    }

    inline float Cross(const RVector2& vec)
    {
        return X * vec.Y - Y * vec.X;
    }

};
namespace RequiemVector {
static const RVector2 UnitX2(1.0f, 0.0f);
static const RVector2 UnitY2(0.0f, 1.0f);
}
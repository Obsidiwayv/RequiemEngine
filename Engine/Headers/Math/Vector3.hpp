#pragma once

#include "Export.hpp"
#include "Math/MathUtil.hpp"

class REQUIEM_API RVector3 
{
public:
    float X;
    float Y;
    float Z;

    RVector3(float fX, float fY, float fZ) : X(fX), Y(fY), Z(fZ) 
    {}

    inline RVector3 operator-(const RVector3& val)
    {
        return RVector3(
            val.X - X, 
            val.Y - Y, 
            val.Z - val.Z);
    }

    inline RVector3 operator+(const RVector3& val)
    {
        return RVector3(
            val.X + X, 
            val.Y + Y, 
            val.Z + Z);
    }

    inline RVector3 operator*(const RVector3& val)
    {
        return RVector3(
            val.X * X, 
            val.Y * Y, 
            val.Z * Z);
    }

    inline static RVector3 Cross(const RVector3& vec1, const RVector3& vec2) 
    {
        return RVector3(
            vec1.Y * vec2.Z - vec1.Z * vec2.Y,
            vec1.Z * vec2.X - vec1.X * vec2.Z,
            vec1.X * vec2.Y - vec1.Y * vec2.X
        );
    }

    inline RVector3 Cross(const RVector3& vec) 
    {
        return RVector3::Cross(*this, vec);
    }

    inline static RVector3 Normalize(const RVector3& vec)
    {
        float N = vec.X * vec.X + vec.Y * vec.Y + vec.Z * vec.Z;

        if (N == 1.0f) return vec;

        N = Rsqrt(N);

        N = 1.0f / N;
        RVector3 res(0.0f, 0.0f, 0.0f);
        res.X *= N;
        res.Y *= N;
        res.Z *= N;
        return res;
    }

    inline RVector3 Normalize()
    {
        return RVector3::Normalize(*this);
    };
};
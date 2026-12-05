/**
 * @file vec3.hpp
 * @brief Vec3 type and vector operations.
 */

#pragma once

#include <math.h>

#include "lib/common/typedefs.hpp"

namespace sdf2::lib
{

struct Vec3
{
    f32 x, y, z;

    constexpr Vec3 ()
        : x (0.0f), y (0.0f), z (0.0f)
    {}

    constexpr Vec3 (f32 x_, f32 y_, f32 z_)
        : x (x_), y (y_), z (z_)
    {}

    constexpr Vec3 (f32 f)
        : Vec3 (f, f, f)
    {}

    constexpr Vec3 operator- () const
    {
        return {-this->x, -this->y, -this->z};
    }

    constexpr Vec3 operator+ (const Vec3& other) const
    {
        return
        {
            this->x + other.x,
            this->y + other.y,
            this->z + other.z
        };
    }

    constexpr Vec3 operator- (const Vec3& other) const
    {
        return
        {
            this->x - other.x,
            this->y - other.y,
            this->z - other.z
        };
    }

    constexpr Vec3 operator* (f32 scalar) const
    {
        return
        {
            this->x * scalar,
            this->y * scalar,
            this->z * scalar
        };
    }

    constexpr Vec3 operator/ (f32 scalar) const
    {
        return
        {
            this->x / scalar,
            this->y / scalar,
            this->z / scalar
        };
    }

    f32 mag () const
    {
        return sqrtf
        (
            this->x * this->x +
            this->y * this->y +
            this->z * this->z
        );
    }

    Vec3 norm () const
    {
        const f32 m = this->mag ();

        return
        {
            this->x / m,
            this->y / m,
            this->z / m
        };
    }
};

inline constexpr Vec3 X_AXIS {1.0f, 0.0f, 0.0f};
inline constexpr Vec3 Y_AXIS {0.0f, 1.0f, 0.0f};
inline constexpr Vec3 Z_AXIS {0.0f, 0.0f, 1.0f};

inline constexpr f32 dot (const Vec3& a, const Vec3& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline constexpr Vec3 cross (const Vec3& a, const Vec3& b)
{
    return
    {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

/**
 * Element-wise min.
 */
inline constexpr Vec3 min (const Vec3& a, const Vec3& b)
{
    return
    {
        a.x < b.x ? a.x : b.x,
        a.y < b.y ? a.y : b.y,
        a.z < b.z ? a.z : b.z
    };
}

/**
 * Element-wise max.
 */
inline constexpr Vec3 max (const Vec3& a, const Vec3& b)
{
    return
    {
        a.x > b.x ? a.x : b.x,
        a.y > b.y ? a.y : b.y,
        a.z > b.z ? a.z : b.z
    };
}

/**
 * Element-wise abs.
 */
inline Vec3 abs (const Vec3& v)
{
    return
    {
        fabsf (v.x),
        fabsf (v.y),
        fabsf (v.z)
    };
}

/**
 * Rotate by axis-angle.
 */
inline Vec3 rotate (const Vec3& v, const Vec3& axis, f32 deg)
{
    const f32 rad = deg * (f32) M_PI / 180.0f;
    const f32 cos_a = cosf (rad);
    const f32 sin_a = sinf (rad);
    const Vec3 axis_norm = axis.norm ();

    return v * cos_a +
           cross (axis_norm, v) * sin_a +
           axis_norm * (dot (axis_norm, v) * (1.0f - cos_a));
}

} // namespace sdf2::lib
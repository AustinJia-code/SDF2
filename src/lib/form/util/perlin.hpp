/**
 * @file perlin.hpp
 * @brief Basic repeating Perlin noise.
 */

#pragma once

#include <math.h>

#include "lib/common/typedefs.hpp"
#include "lib/common/vec3.hpp"

namespace sdf2::lib::form
{

class Perlin3
{
private:
    Vec3 scale;

    static constexpr u8 permutation[256] =
    {
        151,160,137,91,90,15,131,13,201,95,96,53,194,233,7,225,
        140,36,103,30,69,142,8,99,37,240,21,10,23,190,6,148,
        247,120,234,75,0,26,197,62,94,252,219,203,117,35,11,32,
        57,177,33,88,237,149,56,87,174,20,125,136,171,168,68,175,
        74,165,71,134,139,48,27,166,77,146,158,231,83,111,229,122,
        60,211,133,230,220,105,92,41,55,46,245,40,244,102,143,54,
        65,25,63,161,1,216,80,73,209,76,132,187,208,89,18,169,
        200,196,135,130,116,188,159,86,164,100,109,198,173,186,3,64,
        52,217,226,250,124,123,5,202,38,147,118,126,255,82,85,212,
        207,206,59,227,47,16,58,17,182,189,28,42,223,183,170,213,
        119,248,152,2,44,154,163,70,221,153,101,155,167,43,172,9,
        129,22,39,253,19,98,108,110,79,113,224,232,178,185,112,104,
        218,246,97,228,251,34,242,193,238,210,144,12,191,179,162,241,
        81,51,145,235,249,14,239,107,49,192,214,31,181,199,106,157,
        184,84,204,176,115,121,50,45,127,4,150,254,138,236,205,93,
        222,114,67,29,24,72,243,141,128,195,78,66,215,61,156,180
    };

    // Fast hash
    static i32 hash (i32 x)
    {
        return permutation[x & 255];
    }

    // Smoothed relative u/v
    static f32 fade (f32 t)
    {
        return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
    }

    static f32 lerp (f32 a, f32 b, f32 t)
    {
        return a + t * (b - a);
    }

    // x, y, z are offset of p from vertex
    static f32 grad (i32 h, f32 x, f32 y, f32 z)
    {
        static constexpr f32 gradients[16][3] =
        {
            { 1,  1,  0}, {-1,  1,  0},
            { 1, -1,  0}, {-1, -1,  0},
            { 1,  0,  1}, {-1,  0,  1},
            { 1,  0, -1}, {-1,  0, -1},
            { 0,  1,  1}, { 0, -1,  1},
            { 0,  1, -1}, { 0, -1, -1},
            { 1,  1,  0}, { 0, -1,  1},
            {-1,  1,  0}, { 0, -1, -1}
        };

        const auto& g = gradients[h & 15];

        return g[0] * x + g[1] * y + g[2] * z;
    }

    static f32 noise (f32 x, f32 y, f32 z)
    {
        // XYZ is the reference grid cell.
        i32 X = (i32) floorf (x) & 255;
        i32 Y = (i32) floorf (y) & 255;
        i32 Z = (i32) floorf (z) & 255;

        // xyz is our offset in the grid cell.
        x -= floorf (x);
        y -= floorf (y);
        z -= floorf (z);

        // uvw are interpolation weights, courtesy of Ken Perlin.
        f32 u = fade (x);
        f32 v = fade (y);
        f32 w = fade (z);

        // Pseudo-random vertex vectors, one dim at a time.
        i32 h0Y = hash (X) + Y;
        i32 h00Z = hash (h0Y) + Z;
        i32 h01Z = hash (h0Y + 1) + Z;

        i32 h1Y = hash (X + 1) + Y;
        i32 h10Z = hash (h1Y) + Z;
        i32 h11Z = hash (h1Y + 1) + Z;

        // Interpolate along Z
        return lerp
        (
            // Interpolate along Y
            lerp
            (
                // Interpolate along X
                lerp (grad (hash (h00Z), x, y, z),
                      grad (hash (h10Z), x - 1.0f, y, z), u),
                lerp (grad (hash (h01Z), x, y - 1.0f, z),
                      grad (hash (h11Z), x - 1.0f, y - 1.0f, z), u),
                v
            ),
            lerp
            (
                lerp (grad (hash (h00Z + 1), x, y, z - 1.0f),
                      grad (hash (h10Z + 1), x - 1.0f, y, z - 1.0f), u),
                lerp (grad (hash (h01Z + 1), x, y - 1.0f, z - 1.0f),
                      grad (hash (h11Z + 1), x - 1.0f, y - 1.0f, z - 1.0f), u),
                v
            ),
            w
        ) / 1.5f;
    }

public:
    Perlin3 (const Vec3 scale_ = {1.0f})
        : scale (scale_) {}

    /**
     * @return noise approx in [-1, 1]
     */
    f32 get_noise (const Vec3 p) const
    {
        return noise
        (
            p.x * scale.x,
            p.y * scale.y,
            p.z * scale.z
        );
    }
};

} // namespace sdf2::lib::form

/**
 * @file perlin.hpp
 * @brief Basic repeating Perlin noise.
 * 
 * @todo Probably move this to form/util, get rid of hash and coalesce stuff
 */

#pragma once

#include "minis/utils/geo_utils.hpp"
#include <bit>
#include <cstdint>

namespace gu = gutils;

namespace sdf::common::perlin
{

class Perlin3
{
private:
    gu::vec3_t scale;

    static constexpr int permutation[256] =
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
    static int hash (int x)
    {
        return permutation[x & 255];
    }

    // Smoothed relative u/v
    static double fade (double t)
    {
        return t * t * t * (t * (t * 6.0 - 15.0) + 10.0);
    }

    static gu::dist_t lerp (gu::dist_t a, gu::dist_t b, double t)
    {
        return a + t * (b - a);
    }

    // x, y, z are offset of p from vertex
    static double grad (int hash, double x, double y, double z)
    {
        static constexpr double gradients[16][3] =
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

        const auto& g = gradients[hash & 15];

        return g[0] * x + g[1] * y + g[2] * z;
    }

    static gu::dist_t noise (gu::dist_t x, gu::dist_t y, gu::dist_t z)
    {
        // XYZ is the reference grid cell.
        int X = (int) std::floor (x) & 255;
        int Y = (int) std::floor (y) & 255;
        int Z = (int) std::floor (z) & 255;

        // xyz is our offset in the grid cell.
        x -= std::floor (x);
        y -= std::floor (y);
        z -= std::floor (z);

        // uvw are interpolation weights, courtesy of Ken Perlin.
        double u = fade (x);
        double v = fade (y);
        double w = fade (z);

        // Pseudo-random vertex vectors, one dim at a time.
        int h0Y = hash (X) + Y;
        int h00Z = hash (h0Y) + Z;
        int h01Z = hash (h0Y + 1) + Z;

        int h1Y = hash (X + 1) + Y;
        int h10Z = hash (h1Y) + Z;
        int h11Z = hash (h1Y + 1) + Z;

        // Interpolate along Z
        return lerp
        (
            // Interpolate along Y
            lerp
            (
                // Interpolate along X
                lerp (grad (hash (h00Z), x, y, z),
                      grad (hash (h10Z), x - 1, y, z), u),
                lerp (grad (hash (h01Z), x, y - 1, z),
                      grad (hash (h11Z), x - 1, y - 1, z), u),
                v
            ),
            lerp
            (
                lerp (grad (hash (h00Z + 1), x, y, z - 1),
                      grad (hash (h10Z + 1), x - 1, y, z - 1), u),
                lerp (grad (hash (h01Z + 1), x, y - 1, z - 1),
                      grad (hash (h11Z + 1), x - 1, y - 1, z - 1), u),
                v
            ),
            w
        ) / 1.5;
    }

public:
    Perlin3 (const gu::vec3_t scale_ = {1.0})
        : scale (scale_) {}

    /**
     * @return noise approx in [-1, 1]
     */
    gu::dist_t get_noise (const gu::vec3_t p) const
    {
        return noise
        (
            p.x * scale.x,
            p.y * scale.y,
            p.z * scale.z
        );
    }
};

} // namespace sdf::util::perlin
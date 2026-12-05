/**
 * @file cylinder.hpp
 * @brief Cylinder primitive.
 */

#pragma once

#include <math.h>

#include "lib/common/form.hpp"

namespace sdf2::lib::form
{

/**
 * Cylinder
 */
class Cylinder : public Form
{
private:
    f32 r;
    f32 h;
    BoundingBox box;

public:
    Cylinder (f32 r_, f32 h_)
        : r (r_), h (h_),
          box {{-r_, -r_, -h_ / 2.0f}, {r_, r_, h_ / 2.0f}}
    {}

    f32 dist (const Vec3& p) const override
    {
        f32 dr = sqrtf (p.x * p.x + p.y * p.y) - r;
        f32 dz = fabsf (p.z) - h / 2.0f;

        f32 out_r = fmaxf (dr, 0.0f);
        f32 out_z = fmaxf (dz, 0.0f);

        return fminf (fmaxf (dr, dz), 0.0f) +
               sqrtf (out_r * out_r + out_z * out_z);
    }

    const BoundingBox& bbox () const override
    {
        return box;
    }
};

/**
 * Make a vertical cylinder form with height h and radius r.
 */
[[nodiscard]] inline FormPtr make_cylinder (f32 r, f32 h)
{
    return std::make_shared<Cylinder> (r, h);
}

} // namespace sdf2::lib::form

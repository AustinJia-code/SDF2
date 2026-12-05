/**
 * @file prism.hpp
 * @brief Generic regular prism generator.
 */

#pragma once

#include <math.h>

#include "lib/common/form.hpp"

namespace sdf2::lib::form
{

/**
 * Generic regular prism
 */
class Prism : public Form
{
private:
    usize n;       // number of sides
    f32 r;         // circumradius
    f32 h;         // height
    BoundingBox box;

    /**
     * Distance from 2d polygon
     */
    f32 dist_2d (const Vec3& q) const
    {
        f32 an = (f32) M_PI / (f32) n;
        f32 acs_x = cosf (an);
        f32 acs_y = sinf (an);

        // Reduce to first sector using positive modulo
        f32 a = atan2f (q.x, q.y);
        f32 bn = a - 2.0f * an * floorf (a / (2.0f * an)) - an;

        f32 len = sqrtf (q.x * q.x + q.y * q.y);
        f32 px = len * cosf (bn) - r * acs_x;
        f32 py = fabsf (len * sinf (bn)) - r * acs_y;

        py += fminf (fmaxf (-py, 0.0f), r * acs_y);

        return sqrtf (px * px + py * py) * (px >= 0.0f ? 1.0f : -1.0f);
    }

public:
    Prism (usize n_, f32 r_, f32 h_)
        : n (n_),
          r (r_),
          h (h_),
          // Overestimate, too lazy to figure out the actual...
          box {{-r_, -r_, -h_ / 2.0f}, {r_, r_, h_ / 2.0f}}
    {}

    f32 dist (const Vec3& q) const override
    {
        f32 dxy = dist_2d (q);
        f32 dz = fabsf (q.z) - h / 2.0f;

        // Case 1: inside
        if (dxy < 0.0f && dz < 0.0f)
            return fmaxf (dxy, dz);
        // Case 2: outside in xy but inside in z
        else if (dxy > 0.0f && dz < 0.0f)
            return dxy;
        // Case 3: inside in xy but outside in z
        else if (dxy < 0.0f && dz > 0.0f)
            return dz;
        // Case 4: outside in both xy and z
        else if (dxy > 0.0f && dz > 0.0f)
            return sqrtf (dxy * dxy + dz * dz);

        // Should never reach
        return 0.0f;
    }

    const BoundingBox& bbox () const override
    {
        return box;
    }
};

/**
 * Make a generic regular circumscribed prism
 */
[[nodiscard]] inline FormPtr make_circprism (usize n, f32 r, f32 h)
{
    return std::make_shared<Prism> (n, r, h);
}

/**
 * Make a generic regular inscribed prism
 */
[[nodiscard]] inline FormPtr make_inscprism (usize n, f32 apothem, f32 h)
{
    f32 r = apothem / cosf ((f32) M_PI / (f32) n);
    return std::make_shared<Prism> (n, r, h);
}

} // namespace sdf2::lib::form

/**
 * @file box.hpp
 * @brief Box primitive.
 */

#pragma once

#include <math.h>

#include "lib/common/form.hpp"

namespace sdf2::lib::form
{

/**
 * Box
 */
class Box : public Form
{
private:
    Vec3 b;
    f32 r;
    BoundingBox box;

public:
    /**
     * b is half the distance the box extends in each direction
     */
    Box (const Vec3& b_)
        : b (abs (b_)),
          box {-b, b}
    {}

    f32 dist (const Vec3& p) const override
    {
        // TODO add r for smooth box
        Vec3 q = abs (p) - b;
        return max (q, Vec3 (0.0f)).mag () +
               fminf (fmaxf (q.x, fmaxf (q.y, q.z)), 0.0f);
    }

    const BoundingBox& bbox () const override
    {
        return box;
    }
};

/**
 * Make a box form with dimensions l, w, h == x, y, z.
 */
[[nodiscard]] inline FormPtr make_box (f32 l, f32 w, f32 h)
{
    return std::make_shared<Box> (Vec3 (l / 2.0f, w / 2.0f, h / 2.0f));
}

} // namespace sdf2::lib::form

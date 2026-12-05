/**
 * @file torus.hpp
 * @brief Torus primitive.
 */

#pragma once

#include "lib/common/form.hpp"

namespace sdf2::lib::form
{

/**
 * Torus
 */
class Torus : public Form
{
private:
    f32 ma_r;
    f32 mi_r;
    BoundingBox box;

public:
    Torus (f32 ma_r_, f32 mi_r_)
        : ma_r (ma_r_), mi_r (mi_r_),
          box {Vec3 (ma_r_ + mi_r_, mi_r_, ma_r_ + mi_r_) * -1.0f,
               Vec3 (ma_r_ + mi_r_, mi_r_, ma_r_ + mi_r_)}
    {}

    f32 dist (const Vec3& p) const override
    {
        Vec3 q =
        {
            // length p.xz - major radius
            Vec3 (p.x, p.z, 0.0f).mag () - ma_r,
            // p.y
            p.y,
            0.0f
        };

        return q.mag () - mi_r;
    }

    const BoundingBox& bbox () const override
    {
        return box;
    }
};

/**
 * Make a Torus form with major radius ma_r, minor radius mi_r
 */
[[nodiscard]] inline FormPtr make_torus (f32 ma_r, f32 mi_r)
{
    return std::make_shared<Torus> (ma_r, mi_r);
}

} // namespace sdf2::lib::form

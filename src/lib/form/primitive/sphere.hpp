/**
 * @file sphere.hpp
 * @brief Sphere primitive.
 */

#pragma once

#include "lib/common/form.hpp"

namespace sdf2::lib::form
{

/**
 * Sphere
 */
class Sphere : public Form
{
private:
    f32 r;
    BoundingBox box;

public:
    Sphere (f32 r_)
        : r (r_), box ({-r_, -r_, -r_}, {r_, r_, r_})
    {}

    f32 dist (const Vec3& p) const override
    {
        return p.mag () - r;
    }

    const BoundingBox& bbox () const override
    {
        return box;
    }
};

/**
 * Make a sphere form with radius r.
 */
[[nodiscard]] inline FormPtr make_sphere (f32 r)
{
    return std::make_shared<Sphere> (r);
}

} // namespace sdf2::lib::form

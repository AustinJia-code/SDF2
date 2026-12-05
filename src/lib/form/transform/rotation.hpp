/**
 * @file rotation.hpp
 * @brief Rotate form around an axis.
 */

#pragma once

#include "lib/common/form.hpp"

namespace sdf2::lib::form
{

/**
 * Rotation
 */
class Rotation : public Form
{
private:
    FormPtr child;
    Vec3 axis;
    f32 degree;
    BoundingBox box;

    BoundingBox compute_bbox () const
    {
        const BoundingBox& b = child->bbox ();

        // All 8 corners
        Vec3 corners[8] =
        {
            {b.min.x, b.min.y, b.min.z},
            {b.max.x, b.min.y, b.min.z},
            {b.min.x, b.max.y, b.min.z},
            {b.max.x, b.max.y, b.min.z},
            {b.min.x, b.min.y, b.max.z},
            {b.max.x, b.min.y, b.max.z},
            {b.min.x, b.max.y, b.max.z},
            {b.max.x, b.max.y, b.max.z}
        };

        Vec3 new_min = rotate (corners[0], axis, degree);
        Vec3 new_max = new_min;

        for (i32 i = 1; i < 8; i++)
        {
            Vec3 r = rotate (corners[i], axis, degree);
            new_min = min (new_min, r);
            new_max = max (new_max, r);
        }

        return {new_min, new_max};
    }

public:
    Rotation (const FormPtr form, const Vec3& axis_, f32 degree_)
        : child (form), axis (axis_), degree (degree_), box (compute_bbox ())
    {}

    f32 dist (const Vec3& p) const override
    {
        return child->dist (rotate (p, axis, -degree));
    }

    const BoundingBox& bbox () const override
    {
        return box;
    }
};

/**
 * Rotate a form
 */
[[nodiscard]] inline FormPtr add_rotation (const FormPtr form,
                                           const Vec3& axis,
                                           f32 degree)
{
    return std::make_shared<Rotation> (form, axis, degree);
}

} // namespace sdf2::lib::form

/**
 * @file mirror.hpp
 * @brief Mirror form across a plane.
 */

#pragma once

#include "lib/common/form.hpp"

namespace sdf2::lib::form
{

/**
 * Mirror
 */
class Mirror : public Form
{
private:
    FormPtr form;
    Vec3 normal;
    Vec3 offset;
    BoundingBox box;

    Vec3 reflect (const Vec3& v) const
    {
        f32 d = dot (v - offset, normal);
        return v - normal * (2.0f * d);
    }

    BoundingBox compute_bbox () const
    {
        const BoundingBox& b = form->bbox ();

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

        Vec3 new_min = reflect (corners[0]);
        Vec3 new_max = new_min;

        for (i32 i = 1; i < 8; i++)
        {
            Vec3 r = reflect (corners[i]);
            new_min = min (new_min, r);
            new_max = max (new_max, r);
        }

        return {new_min, new_max};
    }

public:
    Mirror (FormPtr form_, const Vec3& normal_,
            const Vec3& offset_)
        : form (form_),
          normal (normal_.norm ()),
          offset (offset_),
          box (compute_bbox ())
    {}

    f32 dist (const Vec3& p) const override
    {
        return form->dist (reflect (p));
    }

    const BoundingBox& bbox () const override
    {
        return box;
    }
};

/**
 * Mirror a form across a plane defined by a normal and an offset point.
 */
[[nodiscard]] inline FormPtr add_mirror (
    const FormPtr form,
    const Vec3& normal,
    const Vec3& offset = {0.0f})
{
    return std::make_shared<Mirror> (form, normal, offset);
}

} // namespace sdf2::lib::form

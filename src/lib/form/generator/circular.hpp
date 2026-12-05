/**
 * @file circular.hpp
 * @brief Circular generator.
 */

#pragma once

#include <math.h>
#include <vector>

#include "lib/common/form.hpp"
#include "lib/form/boolean/union.hpp"
#include "lib/form/transform/rotation.hpp"
#include "lib/form/transform/translation.hpp"

namespace sdf2::lib::form
{

/**
 * Circular
 */
class Circular : public Form
{
private:
    // NOT child.
    FormPtr form;

    static FormPtr build_instances (const FormPtr child,
                                    usize count_,
                                    const Vec3& axis_,
                                    f32 radius_)
    {
        std::vector<FormPtr> instances;

        // Get perpendicular axis for translation w/ arbitrary coplanar vec
        const Vec3 copl = (fabsf (axis_.x) < 0.9f)
            ? Vec3 (1.0f, 0.0f, 0.0f)
            : Vec3 (0.0f, 1.0f, 0.0f);
        const Vec3 perp = cross (axis_, copl).norm () * radius_;
        const FormPtr translated = add_translation (child, perp);

        f32 angle_step = 360.0f / (f32) count_;

        for (usize i = 0; i < count_; i++)
        {
            f32 angle = (f32) i * angle_step;

            instances.push_back
            (
                add_rotation
                (
                    translated,
                    axis_,
                    angle
                )
            );
        }

        return build_union (instances);
    }

public:
    Circular (const FormPtr child, usize count_,
              const Vec3& axis_, f32 radius_)
        : form (build_instances (child, count_, axis_, radius_))
    {}

    f32 dist (const Vec3& p) const override
    {
        return form->dist (p);
    }

    const BoundingBox& bbox () const override
    {
        return form->bbox ();
    }
};

/**
 * Build a circular pattern from a given form.
 */
[[nodiscard]] inline FormPtr gen_circular (const FormPtr child,
                                                     usize count,
                                                     const Vec3& axis,
                                                     f32 radius)
{
    return std::make_shared<Circular> (child, count, axis, radius);
}

} // namespace sdf2::lib::form

/**
 * @file pattern.hpp
 * @brief Circular pattern.
 */

#pragma once

#include <vector>
#include "minis/utils/math_utils.hpp"
#include "core/common/form.hpp"
#include "core/form/transform/rotation.hpp"
#include "core/form/transform/translation.hpp"
#include "core/form/boolean/union.hpp"

/**
 * Pattern
 */
class Pattern : public Form
{
private:
    // NOT child.
    FormPtr form;

public:
    Pattern (const FormPtr child, size_t count_, const gu::vec3_t& axis_,
             gu::dist_t radius_)
    {
        std::vector<FormPtr> instances;

        // Get perpendicular axis for translation w/ arbitrary coplanar vec
        const gu::vec3_t copl = (std::abs (axis_.x) < 0.9)
                         ? gu::vec3_t (1, 0, 0)
                         : gu::vec3_t (0, 1, 0);
        const gu::vec3_t perp = gu::norm (gu::cross (axis_, copl)) * radius_;
        const FormPtr translated = add_translation (child, perp);

        double angle_step = 360.0 / count_;
        
        for (size_t i = 0; i < count_; i++)
        {
            double angle = i * angle_step;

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

        form = build_union (instances);
    }

    gu::dist_t dist (const gu::vec3_t& p) const override
    {
        return form->dist (p);
    }

    BoundingBox bbox () const override
    {
        return form->bbox();
    }
};

/**
 * Build a pattern from a given form.
 */
[[nodiscard]] FormPtr build_pattern (const FormPtr child, size_t count,
                                     const gu::vec3_t& axis, gu::dist_t radius)
{
    return std::make_shared<Pattern> (child, count, axis, radius);
}
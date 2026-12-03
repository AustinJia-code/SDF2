/**
 * @file rotation.hpp
 * @brief Rotate form around an axis.
 */

#pragma once

#include <array>
#include "core/common/form.hpp"

// TODO: Move these somewhere else.
const gu::vec3_t X_AXIS = gu::vec3_t (1, 0, 0);
const gu::vec3_t Y_AXIS = gu::vec3_t (0, 1, 0);
const gu::vec3_t Z_AXIS = gu::vec3_t (0, 0, 1);

/**
 * Rotation
 */
class Rotation : public Form
{
private:
    FormPtr child;
    gu::vec3_t axis;
    double degree;

public:
    Rotation (const FormPtr form, const gu::vec3_t& axis_, double degree_)
        : child (form), axis (axis_), degree (degree_) {}

    gu::dist_t dist (const gu::vec3_t& p) const override
    {
        return child->dist (gu::rotate (p, axis, -degree));
    }

    BoundingBox bbox () const override
    {
        BoundingBox b = child->bbox();
        
        // All 8 corners
        std::array<gu::vec3_t, 8> corners =
        {{
            {b.min.x, b.min.y, b.min.z},
            {b.max.x, b.min.y, b.min.z},
            {b.min.x, b.max.y, b.min.z},
            {b.max.x, b.max.y, b.min.z},
            {b.min.x, b.min.y, b.max.z},
            {b.max.x, b.min.y, b.max.z},
            {b.min.x, b.max.y, b.max.z},
            {b.max.x, b.max.y, b.max.z}
        }};

        gu::vec3_t new_min = gu::rotate (corners[0], axis, degree);
        gu::vec3_t new_max = new_min;
        
        for (int i = 1; i < 8; i++)
        {
            gu::vec3_t r = gu::rotate (corners[i], axis, degree);
            new_min = gu::min (new_min, r);
            new_max = gu::max (new_max, r);
        }
        
        return {new_min, new_max};
    }
};

/**
 * Rotate a form
 */
[[nodiscard]] FormPtr add_rotation (const FormPtr form, const gu::vec3_t& axis,
                                    double degree)
{
    return std::make_shared<Rotation> (form, axis, degree);
}
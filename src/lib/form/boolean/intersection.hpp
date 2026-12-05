/**
 * @file intersection.hpp
 * @brief Intersection form operation.
 */

#pragma once

#include <math.h>
#include <vector>

#include "lib/common/form.hpp"

namespace sdf2::lib::form
{

/**
 * Intersection
 */
class Intersection : public Form
{
private:
    std::vector<FormPtr> children;
    f32 k;
    BoundingBox box;

    static f32 smax (f32 a, f32 b, f32 k_)
    {
        f32 h = fmaxf (k_ - fabsf (a - b), 0.0f) / k_;
        return fmaxf (a, b) - h * h * h * k_ / 4.0f;
    }

    static BoundingBox compute_bbox (const std::vector<FormPtr>& forms)
    {
        if (forms.empty ())
            return {};

        BoundingBox result = forms[0]->bbox ();

        for (usize i = 1; i < forms.size (); ++i)
        {
            const BoundingBox& b = forms[i]->bbox ();
            result.min = max (result.min, b.min);
            result.max = min (result.max, b.max);
        }

        return result;
    }

public:
    Intersection (const std::vector<FormPtr>& forms, f32 k_ = 0.0f)
        : children (forms),
          k (k_),
          box (compute_bbox (forms))
    {}

    f32 dist (const Vec3& p) const override
    {
        f32 result = children[0]->dist (p);

        for (usize i = 1; i < children.size (); ++i)
        {
            f32 d = children[i]->dist (p);
            result = (k == 0.0f)
                   ? fmaxf (result, d)
                   : smax (result, d, k);
        }

        return result;
    }

    const BoundingBox& bbox () const override
    {
        return box;
    }
};

/**
 * Build an intersection form of a and b with smoothing.
 */
[[nodiscard]] inline FormPtr build_intersection (const FormPtr a,
                                                         const FormPtr b,
                                                         f32 k = 0.0f)
{
    return std::make_shared<Intersection> (std::vector<FormPtr>{a, b}, k);
}

/**
 * Build an intersection form of multiple forms with smoothing.
 */
[[nodiscard]] inline FormPtr build_intersection (
    const std::vector<FormPtr>& forms,
    f32 k = 0.0f)
{
    return std::make_shared<Intersection> (forms, k);
}

} // namespace sdf2::lib::form

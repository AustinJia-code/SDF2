/**
 * @file union.hpp
 * @brief Union form operation.
 *
 * @bug
 *      - Strange behavior on coplaner unions w/ k > 0, likely need normals to
 *        fix
 */

#pragma once

#include <math.h>
#include <vector>

#include "lib/common/form.hpp"

namespace sdf2::lib::form
{

/**
 * Union
 */
class Union : public Form
{
private:
    std::vector<FormPtr> children;
    f32 k;
    BoundingBox box;

    static f32 smin (f32 a, f32 b, f32 k_)
    {
        f32 h = fmaxf (k_ - fabsf (a - b), 0.0f) / k_;
        return fminf (a, b) - h * h * h * k_ / 6.0f;
    }

    static BoundingBox compute_bbox (const std::vector<FormPtr>& forms)
    {
        if (forms.empty ())
            return {};

        BoundingBox result = forms[0]->bbox ();

        for (usize i = 1; i < forms.size (); ++i)
        {
            const BoundingBox& b = forms[i]->bbox ();
            result.min = min (result.min, b.min);
            result.max = max (result.max, b.max);
        }

        return result;
    }

public:
    Union (const std::vector<FormPtr>& forms, f32 k_ = 0.0f)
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
                ? fminf (result, d)
                : smin (result, d, k);
        }

        return result;
    }

    const BoundingBox& bbox () const override
    {
        return box;
    }
};

/**
 * Build a union form of two forms with smoothing.
 */
[[nodiscard]] inline FormPtr build_union (const FormPtr a,
                                                  const FormPtr b,
                                                  f32 k = 0.0f)
{
    return std::make_shared<Union> (std::vector<FormPtr> {a, b}, k);
}

/**
 * Build a union form of multiple forms with smoothing.
 * @note If fewer than 2 forms are provided, returns nullptr.
 */
[[nodiscard]] inline FormPtr build_union (const std::vector<FormPtr>& forms,
                                                  f32 k = 0.0f)
{
    return forms.size () < 2
        ? nullptr
        : std::make_shared<Union> (forms, k);
}

} // namespace sdf2::lib::form

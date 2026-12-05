/**
 * @file difference.hpp
 * @brief Difference form operation.
 */

#pragma once

#include <math.h>

#include "lib/common/form.hpp"

namespace sdf2::lib::form
{

/**
 * Difference
 */
class Difference : public Form
{
private:
    FormPtr a;
    FormPtr b;
    f32 k;
    BoundingBox box;

public:
    Difference (const FormPtr a_, const FormPtr b_, f32 k_ = 0.0f)
        : a (a_),
          b (b_),
          k (k_),
          // TODO: Anything possible to make this more accurate?
          box (a_->bbox ())
    {}

    f32 dist (const Vec3& p) const override
    {
        if (k == 0.0f)
            return fmaxf (a->dist (p), -b->dist (p));

        f32 a_sdf = a->dist (p);
        f32 b_sdf = b->dist (p);

        f32 h = fmaxf (k - fabsf (a_sdf + b_sdf), 0.0f) / k;

        return fmaxf (a_sdf, -b_sdf) + h * h * k * (1.0f / 4.0f);
    }

    const BoundingBox& bbox () const override
    {
        return box;
    }
};

/**
 * Build a difference form of a and b with smoothing.
 */
[[nodiscard]] inline FormPtr build_difference (const FormPtr a,
                                                       const FormPtr b,
                                                       f32 k = 0.0f)
{
    return std::make_shared<Difference> (a, b, k);
}

} // namespace sdf2::lib::form

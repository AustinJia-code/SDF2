/**
 * @file translation.hpp
 * @brief Translate form laterally.
 */

#pragma once

#include "lib/common/form.hpp"

namespace sdf2::lib::form
{

/**
 * Translation
 */
class Translation : public Form
{
private:
    const FormPtr child;
    Vec3 delta;
    BoundingBox box;

public:
    Translation (const FormPtr form, const Vec3& delta_)
        : child (form),
          delta (delta_),
          box {form->bbox ().min + delta_, form->bbox ().max + delta_}
    {}

    f32 dist (const Vec3& p) const override
    {
        return child->dist (p - delta);
    }

    const BoundingBox& bbox () const override
    {
        return box;
    }
};

/**
 * Translate a form.
 */
[[nodiscard]] inline FormPtr add_translation (const FormPtr form,
                                              const Vec3& delta)
{
    return std::make_shared<Translation> (form, delta);
}

} // namespace sdf2::lib::form

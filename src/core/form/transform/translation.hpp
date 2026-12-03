/**
 * @file translation.hpp
 * @brief Translate form laterally.
 */

#pragma once

#include "core/common/form.hpp"

/**
 * Translation
 */
class Translation : public Form
{
private:
    const FormPtr child;
    gu::vec3_t delta;

public:
    Translation (const FormPtr form, const gu::vec3_t& delta_)
        : child (form), delta (delta_) {}

    gu::dist_t dist (const gu::vec3_t& p) const override
    {
        return child->dist (p - delta);
    }

    BoundingBox bbox () const override
    {
        const BoundingBox b = child->bbox ();
        return {b.min + delta, b.max + delta};
    }
};

/**
 * Translate a form.
 */
[[nodiscard]] FormPtr add_translation (const FormPtr form,
                                       const gu::vec3_t& delta)
{
    return std::make_shared<Translation> (form, delta);
}
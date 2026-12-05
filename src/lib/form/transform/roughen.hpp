/**
 * @file roughen.hpp
 * @brief Roughen surface texture.
 */

#pragma once

#include "lib/common/form.hpp"
#include "lib/form/util/perlin.hpp"

namespace sdf2::lib::form
{

/**
 * Roughen
 */
class Roughen : public Form
{
private:
    FormPtr child;
    f32 amplitude;
    BoundingBox box;

    // NOTE: scale could literally just scale out p,
    // doesnt need to pass in to perlin

    // Poor man's fbm...
    // TODO: Pass in some perlin param struct
    Perlin3 perlin_0 = {0.2f}; // amplitude
    Perlin3 perlin_1 = {0.1f}; // 2 * amplitude

    static BoundingBox compute_bbox (const FormPtr form,
                                     f32 amplitude_)
    {
        const BoundingBox& b = form->bbox ();
        const Vec3 amp_vec {amplitude_};

        // TODO: Properly clamp perlin, adding slack because Perlin3 is approx
        return {b.min - amp_vec * 5.0f, b.max + amp_vec * 5.0f};
    }

public:
    /**
     * Min/max perturbation.
     */
    Roughen (const FormPtr form, f32 amplitude_)
        : child (form),
          amplitude (amplitude_),
          box (compute_bbox (form, amplitude_))
    {}

    f32 dist (const Vec3& p) const override
    {
        return child->dist (p) +
                // TODO: Fix this spaghetti
               perlin_0.get_noise (p) * amplitude +
               perlin_1.get_noise (p) * 2.0f * amplitude;
    }

    const BoundingBox& bbox () const override
    {
        return box;
    }
};

/**
 * Roughen a form
 */
[[nodiscard]] inline FormPtr add_roughen (const FormPtr form,
                                          f32 amplitude)
{
    return std::make_shared<Roughen> (form, amplitude);
}

} // namespace sdf2::lib::form

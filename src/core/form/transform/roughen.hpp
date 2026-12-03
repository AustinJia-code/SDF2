/**
 * @file roughen.hpp
 * @brief Roughen surface texture.
 */

#pragma once

#include "core/common/form.hpp"
#include "core/common/perlin.hpp"

/**
 * Roughen
 */
class Roughen : public Form
{
private:
    FormPtr child;
    gu::dist_t amplitude;

    // NOTE: scale could literally just scale out p,
    // doesnt need to pass in to perlin

    // Poor man's fbm...
    // TODO: Pass in some perlin param struct
    sdf::common::perlin::Perlin3 perlin_0 = {0.2}; // amplitude
    sdf::common::perlin::Perlin3 perlin_1 = {0.1}; // 2 * amplitude

public:
    /**
     * Min/max perturbation.
     */
    Roughen (const FormPtr form, gu::dist_t amplitude_)
        : child (form), amplitude (amplitude_) {}

    gu::dist_t dist (const gu::vec3_t& p) const override
    { 
        return child->dist (p)
                // TODO: Fix this spaghetti
                + perlin_0.get_noise (p) * amplitude
                + perlin_1.get_noise (p) * 2 * amplitude;
    }

    BoundingBox bbox () const override
    {
        const BoundingBox b = child->bbox ();
        const gu::vec3_t amp_vec {amplitude};

        // TODO: Properly clamp perlin, adding slack because Perlin3 is approx
        return {b.min - amp_vec * 5, b.max + amp_vec * 5};
    }
};

/**
 * Roughen a form
 */
[[nodiscard]] FormPtr add_roughen (const FormPtr form, gu::dist_t amplitude)
{
    return std::make_shared<Roughen> (form, amplitude);
}
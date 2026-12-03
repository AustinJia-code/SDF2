/**
 * @file roughen.hpp
 * @brief Roughen surface texture.
 *
 * @todo Make other transforms follow this format for clarity
 *       Add gu::abs (gu::dist_t)
 *       Add tunable perlin params, ESP scale
 *           move it to a separate noise folder ideally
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
    FormPtr base;
    gu::dist_t r;

    // NOTE: scale could literally just scale out p,
    // doesnt need to pass in to perlin

    // Poor man's fbm...
    sdf::common::perlin::Perlin3 perlin_0 = {0.2}; // amplitude r below
    sdf::common::perlin::Perlin3 perlin_1 = {0.1}; // amplitude 2r below

public:
    /**
     * Min/max perturbation.
     */
    Roughen (FormPtr base_, gu::dist_t r_) : base (base_), r (r_) {}

    gu::dist_t dist (const gu::vec3_t& p) const override
    { 
        return base->dist (p)
                + perlin_0.get_noise (p) * r
                + perlin_1.get_noise (p) * 2 * r;
    }

    BoundingBox bbox () const override
    {
        const BoundingBox b = base->bbox ();
        const gu::vec3_t r_vec {r};

        // Adding slack because Perlin3 is approx
        return {b.min - r_vec * 5, b.max + r_vec * 5};
    }
};

/**
 * Stack roughness on a given base form.
 * @return pointer to new root FormPtr
 */
FormPtr stack_roughen (const FormPtr base, gu::dist_t r)
{
    return std::make_shared<Roughen> (base, r);
}
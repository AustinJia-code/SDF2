/**
 * @file tri.hpp
 * @brief Triangle mesh utilities.
 */

#pragma once

#include <vector>

#include "lib/common/typedefs.hpp"
#include "lib/common/vec3.hpp"

namespace sdf2::lib
{

struct Tri
{
    Vec3 v1, v2, v3;

    Vec3 normal () const
    {
        return cross (this->v2 - this->v1, this->v3 - this->v1).norm ();
    }
};

using Trimesh = std::vector<Tri>;

} // namespace sdf2::lib
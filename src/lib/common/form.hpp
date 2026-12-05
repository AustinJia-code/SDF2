/**
 * @file form.hpp
 * @brief Abstract form type for both primitives and composites.
 */

#pragma once

#include <memory>

#include "lib/common/typedefs.hpp"
#include "lib/common/vec3.hpp"

namespace sdf2::lib
{

struct BoundingBox
{
    Vec3 min;
    Vec3 max;
};

class Form
{
public:
    virtual ~Form () = default;
    virtual f32 dist (const Vec3& p) const = 0;
    virtual const BoundingBox& bbox () const = 0;
};

using FormPtr = std::shared_ptr<const Form>;

} // namespace sdf2::lib
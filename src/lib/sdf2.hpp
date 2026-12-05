/**
 * @file sdf2.hpp
 * @brief Include helper for all sdf2 lib components.
 */

#pragma once

#include <stdio.h>

// Boolean operations
#include "form/boolean/union.hpp"
#include "form/boolean/intersection.hpp"
#include "form/boolean/difference.hpp"

// Primitives
#include "form/primitive/sphere.hpp"
#include "form/primitive/box.hpp"
#include "form/primitive/cylinder.hpp"
#include "form/primitive/prism.hpp"
#include "form/primitive/torus.hpp"

// Transforms
#include "form/transform/rotation.hpp"
#include "form/transform/translation.hpp"
#include "form/transform/mirror.hpp"
#include "form/transform/roughen.hpp"

// Generators
#include "form/generator/circular.hpp"

// Marching cubes
#include "march/march.hpp"

// STL export
#include "mesh/stl.hpp"

namespace sdf2::lib
{

// Form builders
using form::make_sphere;
using form::make_box;
using form::make_cylinder;
using form::make_circprism;
using form::make_inscprism;
using form::make_torus;

using form::build_union;
using form::build_intersection;
using form::build_difference;

using form::add_translation;
using form::add_rotation;
using form::add_mirror;
using form::add_roughen;

using form::gen_circular;

// March
using march::marching_cubes;
using mesh::trimesh_to_stl;

inline void form_to_stl (FormPtr form,
                         const char* path,
                         f32 cube_size = 1.0f)
{
    Trimesh trimesh = marching_cubes (form, cube_size);
    auto buf = trimesh_to_stl (trimesh);

    FILE* out = fopen (path, "wb");
    if (out)
    {
        fwrite (buf.data (), 1, buf.size (), out);
        fclose (out);
    }
}

} // namespace sdf2::lib

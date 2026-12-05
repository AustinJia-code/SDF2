/**
 * @file stl.hpp
 * @brief Binary STL file export.
 */

#pragma once

#include <string.h>
#include <vector>

#include "lib/common/tri.hpp"

namespace sdf2::lib::mesh
{

/**
 * Convert trimesh to binary STL buffer.
 * Format: 80B header | uint32 count | per tri: float[3] normal,
 *                                              3x float[3] vert, uint16 attrib
 */
inline std::vector<char> trimesh_to_stl (const Trimesh& mesh)
{
    std::vector<char> buf (80 + 4 + mesh.size () * 50, 0);
    char* p = buf.data ();

    // 80B Header
    p += 80;

    // Triangle count
    u32 count = (u32) mesh.size ();
    memcpy (p, &count, 4);
    p += 4;

    for (const auto& tri : mesh)
    {
        Vec3 n = tri.normal ();

        auto write_vec = [&] (const Vec3& v)
        {
            f32 xyz[3] =
            {
                v.x,
                v.y,
                v.z
            };

            memcpy (p, xyz, 12);
            p += 12;
        };

        write_vec (n);
        write_vec (tri.v1);
        write_vec (tri.v2);
        write_vec (tri.v3);

        // 2B Attribute
        p += 2;
    }

    return buf;
}

} // namespace sdf2::lib::mesh

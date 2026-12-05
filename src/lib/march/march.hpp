/**
 * @file march.hpp
 * @brief Marching Cubes for isosurface extraction.
 * @cite https://www.cs.carleton.edu/cs_comps/0405/shape/marching_cubes.html
 */

#pragma once

#include <math.h>
#include <thread>
#include <vector>

#include "lib/common/form.hpp"
#include "lib/common/tri.hpp"
#include "lib/march/cube_lut.hpp"

namespace sdf2::lib::march
{

inline Trimesh marching_cubes (FormPtr form,
                                       f32 cube_size = 1.0f)
{
    Vec3 min = form->bbox ().min;
    Vec3 max = form->bbox ().max;

    // Make bounds divisible and add padding for easier math
    Vec3 deltas = max - min;
    min.x -= fmodf (deltas.x, cube_size) / 2.0f + cube_size;
    min.y -= fmodf (deltas.y, cube_size) / 2.0f + cube_size;
    min.z -= fmodf (deltas.z, cube_size) / 2.0f + cube_size;
    max.x += fmodf (deltas.x, cube_size) / 2.0f + cube_size;
    max.y += fmodf (deltas.y, cube_size) / 2.0f + cube_size;
    max.z += fmodf (deltas.z, cube_size) / 2.0f + cube_size;

    // Integer cell counts along each axis
    i32 nx = (i32) ceilf ((max.x - min.x) / cube_size);
    i32 ny = (i32) ceilf ((max.y - min.y) / cube_size);
    i32 nz = (i32) ceilf ((max.z - min.z) / cube_size);

    u32 n_threads = (u32) std::thread::hardware_concurrency ();
    if (n_threads == 0)
        n_threads = 4;

    std::vector<Trimesh> thread_meshes (n_threads);
    std::vector<std::thread> threads;
    threads.reserve (n_threads);

    for (u32 tid = 0; tid < n_threads; tid++)
    {
        threads.emplace_back ([&, tid]
        {
            auto& local_mesh = thread_meshes[tid];

            i32 x_start = (i32) (((u32) nx * tid) / n_threads);
            i32 x_end = (i32) (((u32) nx * (tid + 1)) / n_threads);

            // Store planes at x = xi, x=xi+1, cache the bread of the sandwich
            // Index w/ [yi * (nz + 1) + zi], nz +1 b/c holding corners
            i32 plane_stride = nz + 1;
            i32 plane_size = (ny + 1) * plane_stride;

            std::vector<f32> cur_plane (plane_size);
            std::vector<f32> nxt_plane (plane_size);

            auto fill_plane = [&] (std::vector<f32>& plane, i32 xi)
            {
                f32 x = min.x + (f32) xi * cube_size;
                for (i32 yi = 0; yi <= ny; yi++)
                for (i32 zi = 0; zi <= nz; zi++)
                    plane[yi * plane_stride + zi] =
                        form->dist
                        ({
                            x,
                            min.y + (f32) yi * cube_size,
                            min.z + (f32) zi * cube_size
                        });
            };

            fill_plane (cur_plane, x_start);

            // March loop
            for (i32 xi = x_start; xi < x_end; xi++)
            {
                fill_plane (nxt_plane, xi + 1);

                f32 x = min.x + (f32) xi * cube_size;

                for (i32 yi = 0; yi < ny; yi++)
                for (i32 zi = 0; zi < nz; zi++)
                {
                    // Get cube vertices
                    i32 i00 =  yi      * plane_stride + zi;
                    i32 i10 = (yi + 1) * plane_stride + zi;
                    i32 i01 =  yi      * plane_stride + zi + 1;
                    i32 i11 = (yi + 1) * plane_stride + zi + 1;

                    f32 v_sdf[8] =
                    {
                        cur_plane[i00], // v0 (0,0,0)
                        nxt_plane[i00], // v1 (1,0,0)
                        nxt_plane[i10], // v2 (1,1,0)
                        cur_plane[i10], // v3 (0,1,0)
                        cur_plane[i01], // v4 (0,0,1)
                        nxt_plane[i01], // v5 (1,0,1)
                        nxt_plane[i11], // v6 (1,1,1)
                        cur_plane[i11], // v7 (0,1,1)
                    };

                    u8 v_flags = 0;
                    for (i32 i = 0; i < 8; i++)
                        v_flags |= (u8) ((v_sdf[i] > 0.0f) << i);

                    // Build triangles
                    const i8* edgetris = v_to_etri[v_flags];
                    if (edgetris[0] == -1)
                        continue;

                    f32 y = min.y + (f32) yi * cube_size;
                    f32 z = min.z + (f32) zi * cube_size;

                    Vec3 vert_pos[8];
                    for (i32 i = 0; i < 8; i++)
                    {
                        vert_pos[i] =
                        {
                            x + (f32) v_offsets[i][0] * cube_size,
                            y + (f32) v_offsets[i][1] * cube_size,
                            z + (f32) v_offsets[i][2] * cube_size
                        };
                    }

                    auto lerp = [&] (i8 e)
                    {
                        i8 va = e_to_v[e][0];
                        i8 vb = e_to_v[e][1];
                        f32 t = v_sdf[va] / (v_sdf[va] - v_sdf[vb]);
                        return vert_pos[va] + (vert_pos[vb] - vert_pos[va]) * t;
                    };

                    for (i32 i = 0; edgetris[i] != -1; i += 3)
                    {
                        local_mesh.push_back
                        ({
                            lerp (edgetris[i]),
                            lerp (edgetris[i + 1]),
                            lerp (edgetris[i + 2])
                        });
                    }
                }

                // No need to recompute i + 1 plane
                cur_plane.swap (nxt_plane);
            }
        });
    }

    for (auto& t : threads)
        t.join ();

    Trimesh mesh;
    for (auto& m : thread_meshes)
        mesh.insert (mesh.end (), m.begin (), m.end ());

    return mesh;
}

} // namespace sdf2::lib::march

/**
 * @file wheel.cpp
 * @brief Generates a simple spoked wheel.
 */

#include "lib/sdf2.hpp"
#include <functional>
#include <iostream>
#include <stdlib.h>
#include <string.h>

using namespace sdf2::lib;

inline int sdf_to_stl (int argc, char* argv[], const char* name,
                       std::function<FormPtr ()> build)
{
    const char* out_path = nullptr;
    for (int i = 1; i + 1 < argc; ++i)
    {
        if (strcmp (argv[i], "-o") == 0)
        {
            out_path = argv[i + 1];
            break;
        }
    }

    if (!out_path)
    {
        std::cerr << "Usage: ./" << name << " -o <PATH_TO_STL_OUT>" << std::endl;
        return 1;
    }

    form_to_stl (build (), out_path, 0.2f);

    return EXIT_SUCCESS;
}

int main (int argc, char* argv[])
{
    return sdf_to_stl (argc, argv, "wheel", [] ()
    {
        const f32 rim_r = 20;
        const f32 rim_thick = 2;
        const f32 hub_r = 4;
        const f32 width = 3;
        const usize n_spokes  = 6;

        const f32 spoke_len = rim_r - rim_thick - hub_r;
        const f32 spoke_mid = hub_r + spoke_len / 2;

        auto rim = build_difference
        (
            make_cylinder (rim_r, width),
            make_cylinder (rim_r - rim_thick, width)
        );

        auto hub = make_cylinder
        (
            hub_r,
            width
        );

        auto spoke_shape = add_translation
        (
            make_box (spoke_len, 1.5, width * 0.8),
            Vec3 (spoke_mid, 0, 0)
        );

        auto spokes = gen_circular
        (
            spoke_shape,
            n_spokes,
            Z_AXIS,
            0
        );

        return build_union
        ({
            rim,
            hub,
            spokes
        });
    });
}

/**
 * @file superblob.cpp
 * @brief Generates a superblob to demonstrate all functionality.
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
    return sdf_to_stl (argc, argv, "superblob", [] ()
    {
        auto sphere = add_translation
        (
            make_sphere (28),
            Vec3 (15, 15, 15)
        );

        auto box = add_rotation
        (
            make_box (40, 40, 40),
            Z_AXIS,
            10
        );

        auto cylinder = add_rotation
        (
            add_rotation
            (
                make_cylinder (10, 80),
                Y_AXIS,
                90
            ),
            Z_AXIS,
            45
        );

        return build_difference
        (
            build_union
            (
                sphere,
                box,
                5
            ),
            cylinder,
            5
        );
    });
}

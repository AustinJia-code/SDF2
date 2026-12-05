/**
 * @file prisms.cpp
 * @brief Generates a set of prisms.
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
    return sdf_to_stl (argc, argv, "prisms", [] ()
    {
        auto prism3 = make_inscprism (3, 10, 10);
        auto prism4 = make_inscprism (4, 10, 10);
        auto prism5 = make_circprism (5, 10, 10);
        auto prism6 = make_circprism (6, 10, 10);

        return build_union
        ({
            add_translation (prism3, Vec3 (-15, 0, 0)),
            prism4,
            add_translation (prism5, Vec3 (15, 0, 0)),
            add_translation (prism6, Vec3 (30, 0, 0))
        }, 1);
    });
}

/**
 * @file prisms.cpp
 * @brief Generates a set of prisms.
 */

#include "minis/arg_parser/arg_parser.hpp"
#include "core/sdf2.hpp"
#include <functional>
#include <iostream>

inline int sdf_to_stl (int argc, char* argv[], const char* name,
                       std::function<FormPtr ()> build)
{
    argp::arg_parser argp (argc, argv);

    auto out_arg = argp.get ("o");
    if (!out_arg || out_arg->empty () || out_arg->size () > 1)
    {
        std::cerr << "Usage: ./" << name << " -o <PATH_TO_STL_OUT>" << std::endl;
        return 1;
    }

    form_to_stl (build (), (*out_arg)[0],
    {
        .cube_size  = 0.2,
        .coalesce   = *argp.get_bool ("c"),
        .binary     = *argp.get_bool ("b"),
    });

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
            add_translation (prism3, gu::vec3_t (-15, 0, 0)),
            prism4,
            add_translation (prism5, gu::vec3_t (15, 0, 0)),
            add_translation (prism6, gu::vec3_t (30, 0, 0))
        }, 1);
    });
}

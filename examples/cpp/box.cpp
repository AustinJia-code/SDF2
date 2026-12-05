/**
 * @file box.cpp
 * @brief Generates a box.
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
    return sdf_to_stl (argc, argv, "box", [] ()
    {
        return add_rotation (make_box (40, 40, 40), Z_AXIS, 10);
    });
}

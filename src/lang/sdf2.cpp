/**
 * @file sdf2.cpp
 * @brief SDF2 script interpreter to run an .sdf script.
 *
 * Usage:
 *   ./sdf2 -s <SCRIPT.sdf> -o <OUTPUT.stl>
 */

#include "lang/lexer.hpp"
#include "lang/parser.hpp"
#include "lang/evaluator.hpp"
#include "lib/sdf2.hpp"

#include <fstream>
#include <sstream>
#include <iostream>
#include <string.h>

int main (int argc, char* argv[])
{
    const char* script_path = nullptr;
    const char* out_path = nullptr;

    for (int i = 1; i + 1 < argc; ++i)
    {
        if (strcmp (argv[i], "-s") == 0)
            script_path = argv[++i];
        else if (strcmp (argv[i], "-o") == 0)
            out_path = argv[++i];
    }

    if (!script_path || !out_path)
    {
        std::cerr << "Usage: ./sdf2 -s <SCRIPT.sdf> -o <OUTPUT.stl>"
                  << std::endl;
        return 1;
    }

    std::ifstream file (script_path);
    if (!file)
    {
        std::cerr << "Error: cannot open '" << script_path << "'" << std::endl;
        return 1;
    }

    std::ostringstream ss;
    ss << file.rdbuf ();

    try
    {
        std::string src = ss.str ();
        sdf2::lang::Parser parser (src);
        sdf2::lang::Evaluator evaluator;
        evaluator.run (parser.parse ());

        sdf2::lib::form_to_stl (evaluator.result (), out_path, 0.2f);
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what () << std::endl;
        return 1;
    }

    return 0;
}

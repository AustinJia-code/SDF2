/**
 * @file box_bench.cpp
 * @brief Benchmarking box gen time.
 *
 * ./box_bench
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "lib/sdf2.hpp"

using namespace sdf2::lib;

static FormPtr bench_form;
static Trimesh bench_mesh;
static std::vector<char> stl;

static i64 now_ms ()
{
    struct timespec ts;
    clock_gettime (CLOCK_MONOTONIC, &ts);
    return (i64) ts.tv_sec * 1000 + (i64) ts.tv_nsec / 1000000;
}

template <typename Fn>
static void run_bench (const char* label, i32 warmup, i32 iters, Fn fn)
{
    for (i32 i = 0; i < warmup; ++i)
        fn ();

    i64 total = 0;
    i64 min_t = 0;
    i64 max_t = 0;

    for (i32 i = 0; i < iters; ++i)
    {
        i64 start = now_ms ();
        fn ();
        i64 elapsed = now_ms () - start;

        total += elapsed;
        if (i == 0 || elapsed < min_t) min_t = elapsed;
        if (i == 0 || elapsed > max_t) max_t = elapsed;
    }

    printf ("%s:\nAverage Time: %lldms\nMin Time: %lldms\nMax Time: %lldms\n\n",
            label,
            (long long) (total / iters),
            (long long) min_t,
            (long long) max_t);
}

void march_bench ()
{
    bench_mesh = marching_cubes (bench_form, f32 {0.2f});
}

void t_to_stl_bench ()
{
    stl = trimesh_to_stl (bench_mesh);
}

int main ()
{
    // Build form
    bench_form = add_rotation (make_box (40, 40, 40), Z_AXIS, 10);

    run_bench ("Marching Cubes Benchmark", 0, 1, march_bench);
    run_bench ("STL Conversion Benchmark", 0, 1, t_to_stl_bench);

    return EXIT_SUCCESS;
}

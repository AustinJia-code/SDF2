cmake_minimum_required (VERSION 3.10)
project (SDF2)

set (CMAKE_CXX_STANDARD 23)
set (CMAKE_CXX_STANDARD_REQUIRED ON)

# Build type flags
if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options (-g -O0)
elseif (CMAKE_BUILD_TYPE STREQUAL "Release")
    add_compile_options (-O3 -DNDEBUG)
endif ()

set (SCRIPT_INCLUDES src)

# CPP SDF2 files
file (GLOB CPP_FILES "examples/cpp/*.cpp")

foreach (CPP_FILE ${CPP_FILES})
    get_filename_component (EXEC_NAME ${CPP_FILE} NAME_WE)
    add_executable (${EXEC_NAME} ${CPP_FILE})
    target_include_directories (${EXEC_NAME} PRIVATE ${SCRIPT_INCLUDES})
endforeach ()

# Script lang
add_executable (sdf2 src/lang/sdf2.cpp)
target_include_directories (sdf2 PRIVATE ${SCRIPT_INCLUDES})

# Test directory
add_executable (box_bench tests/box_bench.cpp)
target_include_directories (box_bench PRIVATE ${SCRIPT_INCLUDES})
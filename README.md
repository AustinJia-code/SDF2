# SDF2
Signed Distance Functions for Script Defined FDM.

Programatically define forms with basic primitives, transformations, and
boolean operations.

## Build & Run
1. Build:
```
# Debug
cmake -B build/debug -DCMAKE_BUILD_TYPE=Debug && cmake --build build/debug

# Release (O3)
cmake -B build/release -DCMAKE_BUILD_TYPE=Release && cmake --build build/release
```
2. Recommended run cmds from `build/release`:
```
# For .sdf
./sdf2 -s <PATH_TO_SDF> -o <PATH_TO_STL_OUT>

# For .cpp
./<FILE_NAME> -o <PATH_TO_STL_OUT>
```

## To Do
#### P0
* Decide if lang is worth supporting
    * Like the idea of pivot to a Lua interface
* 2D Shapes, loft gen
* Good lossy compression
    * Decimate and coalesce sucked, look at edgebreak

#### P1
* See about removing defaults, maybe more effort than worth
* See about streamlining all updates (lib, lang, etc) when adding new features
* Documentation
    * Function docs
    * Lang support docs
    * Some demos

#### Future
* **Frontend**
* GPU
* Dual contouring/marching
* Tests
* Linear pattern (?)
* Tree simplification
* Bounding box optimizations
* Matrix transformations, compositions
* 2D gen skewed loft, twist

## Acknowledgements
* Michael Fogelman: [fogleman/sdf](https://github.com/fogleman/sdf)
* Inigo Quilez: https://iquilezles.org/articles/distfunctions/
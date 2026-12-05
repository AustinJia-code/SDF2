# SDF2
### About
Signed Distance Functions for Script Defined FDM

Programatically define forms with basic primitives, transformations, and
boolean operations.

### Build & Run
1. Install Dependencies:
```
git clone https://github.com/AustinJia-code/Mini-HPPs.git ./dep/minis
```
2. Build:
```
# Debug
cmake -B build/debug -DCMAKE_BUILD_TYPE=Debug && cmake --build build/debug

# Release (O3)
cmake -B build/release -DCMAKE_BUILD_TYPE=Release && cmake --build build/release
```
3. Recommended run cmds from `build/release`:
```
# For .sdf
./sdf2 -s <PATH_TO_SDF> -bo <PATH_TO_STL_OUT>

# For .cpp
./<FILE_NAME> -bo <PATH_TO_STL_OUT>
```

### Acknowledgements
* Michael Fogelman: [fogleman/sdf](https://github.com/fogleman/sdf)
* Inigo Quilez: https://iquilezles.org/articles/distfunctions/

### To Do
#### P0
* Namespaces
* Get rid of minis dep
    * Rewrite used minis, minimal stdlib
    * Transition to f32 and generally clearer type aliases
* Clean Perlin (maybe just native in roughen?)
* Get rid of coalesce code
* Rename `pattern` to `circular`
* Get rid of .stl string out and associated flags
* Decide if lang is worth supporting
    * Like the idea of pivot to a Python interface

#### P1
* See about removing defaults, maybe more effort than worth
* See about streamlining all updates (core, lang, etc) when adding new features
* Reduce stdlib deps
* Documentation
    * Function docs
    * Lang support docs
    * Some demos

#### Future
* **Frontend**
* GPU
* Dual contouring/marching
* Tests
* Good lossy compression
* **Loft between 2D**
* Revolve (2D/3D?)
* Linear pattern (?)
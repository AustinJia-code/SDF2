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

### To Do
* Cleanup 
    * Get rid of defaults, too opaque on revisit
    * General reorganization
    * Namespaces, general refactors for clarity
* Dual Contouring/Marching
* Add keywords for coalesce (?), cube size etc. in lang.
* Rewrite vec, switch dist_t to f32
* Get rid of minis dep
* Get rid of coalesce
* Frontend?

### Acknowledgements
* Michael Fogelman: [fogleman/sdf](https://github.com/fogleman/sdf)
* Inigo Quilez: https://iquilezles.org/articles/distfunctions/

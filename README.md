# math-from-scratch-cpp

Math implemented from scratch in C++17, with no external dependencies. The notes live in study-repo; this is the matching code.

| Topic | Module | Contents |
|---|---|---|
| probability | `markov` | Markov chains |
| linearalgebra | `matrix` | Generic matrix: add, subtract, scale, multiply, transpose, symmetric and permutation checks |

## Layout

```
src/<topic>/<subtopic>/     library code, e.g. linearalgebra/matrix
tests/<topic>/<subtopic>/   test_<subtopic>.cpp, run by CTest
```

Include headers as `#include "linearalgebra/matrix/matrix.hpp"`; the namespace is `mfs::linearalgebra::matrix`.

Class templates declare in `.hpp` and define in `.tpp`, which the `.hpp` includes at its end, so any type with the needed operations works.

## Build and test

```bash
cmake --preset default
cmake --build build
ctest --test-dir build --output-on-failure
```

Tests use plain `assert`, with no test framework. The linear algebra tests check properties (associativity, `(AB)ᵀ = BᵀAᵀ`, and so on) on random integer matrices with a fixed seed, compared exactly.

## Adding a module

1. Create `src/<topic>/<subtopic>/` with `<subtopic>.hpp`, plus a `.cpp` or `.tpp` if needed.
2. In the same directory, write a `CMakeLists.txt` with `add_mfs_library(<subtopic> SOURCES <subtopic>.cpp)`. Leave out `SOURCES` for a header-only library. The alias is `mfs::<subtopic>`.
3. Add `add_subdirectory(<subtopic>)` to `src/<topic>/CMakeLists.txt`. A new topic also needs a line in `src/CMakeLists.txt`.
4. Write `tests/<topic>/<subtopic>/test_<subtopic>.cpp` and add `add_mfs_test(<subtopic> <topic>/<subtopic>)` to `tests/CMakeLists.txt`.

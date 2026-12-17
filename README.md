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

Everything is generic: functions and classes are templates, declared in the `.hpp` and defined in the `.cpp`, which explicitly instantiates them for the built-in arithmetic types (see the bottom of each `.cpp`).

## Build and test

```bash
cmake --preset default
cmake --build build
ctest --test-dir build --output-on-failure
```

Tests use plain `assert`, with no test framework. The linear algebra tests check properties (associativity, `(AB)ᵀ = BᵀAᵀ`, and so on) on random integer matrices with a fixed seed, compared exactly.

## Adding a module

CMake discovers modules automatically; no `CMakeLists.txt` edits are needed.

1. Create `src/<topic>/<subtopic>/<subtopic>.hpp`, plus any `.cpp` files next to it. With no `.cpp` the library is header-only. It is available as `mfs::<subtopic>`.
2. Write `tests/<topic>/<subtopic>/test_<subtopic>.cpp`. It is registered as test `<subtopic>`.
3. **Dependencies are the `#include`s.** If a module (or a test) includes `"<topic>/<other>/<other>.hpp"`, it is linked against `mfs::<other>` automatically.

New files are picked up on the next `cmake --build`.

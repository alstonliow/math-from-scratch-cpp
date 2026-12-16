# math-from-scratch-cpp

Implementing math from scratch in C++17.

## Layout

```
src/<topic>/       library code for one topic (e.g. probability)
tests/<topic>/     test_<topic>.cpp, registered via CTest
```

## Build & test

```bash
cmake --preset default   # uses clang++
cmake --build build
ctest --test-dir build --output-on-failure
```

## Adding a topic

1. Create `src/<topic>/` with `CMakeLists.txt`, `<topic>.hpp`, `<topic>.cpp`
   (use `src/probability` as a template; target name = `<topic>`, alias `mfs::<topic>`).
2. Add `add_subdirectory(<topic>)` to `src/CMakeLists.txt`.
3. Add `tests/<topic>/test_<topic>.cpp` and `add_mfs_test(<topic>)` to `tests/CMakeLists.txt`.

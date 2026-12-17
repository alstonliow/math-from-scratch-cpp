# Plain-assert tests registered with CTest (no external dependencies).
# Helper: add_mfs_test(<module> <dir>) builds tests/<dir>/test_<module>.cpp
function(add_mfs_test module dir)
    add_executable(test_${module} ${dir}/test_${module}.cpp)
    target_link_libraries(test_${module} PRIVATE mfs::${module})
    add_test(NAME ${module} COMMAND test_${module})
endfunction()

add_mfs_test(markov probability/markov)
add_mfs_test(matrix linearalgebra/matrix)

# Plain-assert tests registered with CTest (no external dependencies).
# Helper: add_mfs_test(<module>) builds tests/<module>/test_<module>.cpp
function(add_mfs_test module)
    add_executable(test_${module} ${module}/test_${module}.cpp)
    target_link_libraries(test_${module} PRIVATE mfs::${module})
    add_test(NAME ${module} COMMAND test_${module})
endfunction()

add_mfs_test(probability)

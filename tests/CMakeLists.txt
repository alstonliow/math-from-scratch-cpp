# Plain-assert tests registered with CTest (no external dependencies).
# Discovered automatically: tests/<topic>/<module>/test_<module>.cpp becomes
# test `<module>`, linked against mfs::<module> and every other module the
# test file #includes.
file(GLOB_RECURSE test_files CONFIGURE_DEPENDS
     ${CMAKE_CURRENT_SOURCE_DIR}/*/*/test_*.cpp)

foreach(file IN LISTS test_files)
    get_filename_component(name ${file} NAME_WE)
    string(REGEX REPLACE "^test_" "" module ${name})
    if(NOT module IN_LIST MFS_MODULES)
        message(WARNING "${file}: no module named '${module}'")
        continue()
    endif()
    add_executable(${name} ${file})
    mfs_included_modules(deps ${file})
    target_link_libraries(${name} PRIVATE mfs::${module})
    foreach(dep IN LISTS deps)
        if(dep IN_LIST MFS_MODULES AND NOT dep STREQUAL module)
            target_link_libraries(${name} PRIVATE mfs::${dep})
        endif()
    endforeach()
    add_test(NAME ${module} COMMAND ${name})
endforeach()

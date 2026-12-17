# add_mfs_library(<name> [SOURCES <files>...])
# Defines library <name> with alias mfs::<name>. Without SOURCES it is
# header-only. src/ is exposed so includes look like:
#   #include "<topic>/<subtopic>/<name>.hpp"
function(add_mfs_library name)
    cmake_parse_arguments(ARG "" "" "SOURCES" ${ARGN})
    if(ARG_SOURCES)
        add_library(${name} ${ARG_SOURCES})
        set(scope PUBLIC)
    else()
        add_library(${name} INTERFACE)
        set(scope INTERFACE)
    endif()
    add_library(mfs::${name} ALIAS ${name})
    target_include_directories(${name} ${scope} ${PROJECT_SOURCE_DIR}/src)
endfunction()

# One subdirectory per math topic. To add a new topic, create src/<name>/
# with its own CMakeLists.txt and add it here.
add_subdirectory(probability)
add_subdirectory(linearalgebra)

# Modules are discovered automatically: any src/<topic>/<module>/<module>.hpp
# defines a library `<module>` (alias mfs::<module>).
#   - all *.cpp next to it are its sources; with none it is header-only;
#   - it links every other module it #includes (see cmake/mfs.cmake), so
#     dependencies need no CMake edits.
# To add a module just create the files; no CMakeLists.txt is needed.
file(GLOB topic_dirs CONFIGURE_DEPENDS LIST_DIRECTORIES true
     RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/*)

set(MFS_MODULES "")
foreach(topic IN LISTS topic_dirs)
    if(NOT IS_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/${topic})
        continue()
    endif()
    file(GLOB module_dirs CONFIGURE_DEPENDS LIST_DIRECTORIES true
         RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}/${topic}
         ${CMAKE_CURRENT_SOURCE_DIR}/${topic}/*)
    foreach(module IN LISTS module_dirs)
        set(dir ${CMAKE_CURRENT_SOURCE_DIR}/${topic}/${module})
        if(NOT EXISTS ${dir}/${module}.hpp)
            continue()
        endif()
        file(GLOB sources CONFIGURE_DEPENDS ${dir}/*.cpp)
        if(sources)
            add_library(${module} ${sources})
            set(scope PUBLIC)
        else()
            add_library(${module} INTERFACE)
            set(scope INTERFACE)
        endif()
        add_library(mfs::${module} ALIAS ${module})
        target_include_directories(${module} ${scope} ${PROJECT_SOURCE_DIR}/src)
        list(APPEND MFS_MODULES ${module})
        set(MFS_${module}_FILES ${sources} ${dir}/${module}.hpp)
        set(MFS_${module}_SCOPE ${scope})
    endforeach()
endforeach()

# Second pass, once every target exists: link what each module includes.
foreach(module IN LISTS MFS_MODULES)
    file(GLOB headers CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/src/*/${module}/*.hpp)
    mfs_included_modules(deps ${MFS_${module}_FILES} ${headers})
    foreach(dep IN LISTS deps)
        if(dep IN_LIST MFS_MODULES AND NOT dep STREQUAL module)
            target_link_libraries(${module} ${MFS_${module}_SCOPE} mfs::${dep})
        endif()
    endforeach()
endforeach()

# Make the module list visible to tests/.
set(MFS_MODULES ${MFS_MODULES} PARENT_SCOPE)

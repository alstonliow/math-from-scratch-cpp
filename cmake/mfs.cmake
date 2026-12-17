# Helpers shared by src/ and tests/.

# mfs_included_modules(<out-var> <file>...)
# Sets <out-var> to the module names whose header "<topic>/<module>/..." is
# #included by any of the given files. This is how dependencies are declared:
# a module depends on whatever it includes.
function(mfs_included_modules out)
    set(found "")
    foreach(file IN LISTS ARGN)
        file(STRINGS ${file} lines
             REGEX "^[ \t]*#[ \t]*include[ \t]*\"[A-Za-z0-9_]+/[A-Za-z0-9_]+/[^\"]+\"")
        foreach(line IN LISTS lines)
            string(REGEX REPLACE "^[^\"]*\"[^/]+/([^/]+)/.*$" "\\1" module "${line}")
            list(APPEND found ${module})
        endforeach()
    endforeach()
    list(REMOVE_DUPLICATES found)
    set(${out} ${found} PARENT_SCOPE)
endfunction()

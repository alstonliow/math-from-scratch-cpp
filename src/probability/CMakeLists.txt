add_library(probability probability.cpp)
add_library(mfs::probability ALIAS probability)
# Expose src/ so includes look like: #include "probability/probability.hpp"
target_include_directories(probability PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)

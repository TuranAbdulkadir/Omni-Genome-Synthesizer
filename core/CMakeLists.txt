cmake_minimum_required(VERSION 3.14)
project(OmniGenomeCore VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Optimize for extreme performance
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -march=native -funroll-loops")

include_directories(include)

add_library(fm_index src/fm_index.cpp)
add_executable(omni_aligner src/main.cpp)
target_link_libraries(omni_aligner fm_index)

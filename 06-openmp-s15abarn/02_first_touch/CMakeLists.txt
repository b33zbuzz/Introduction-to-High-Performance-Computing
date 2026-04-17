cmake_minimum_required(VERSION 3.24)
project(parallel_vec_add VERSION 1.0 LANGUAGES CXX)

if(NOT DEFINED CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 20)
endif()
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenMP REQUIRED)

add_subdirectory(tests)
add_subdirectory(benchmarks)

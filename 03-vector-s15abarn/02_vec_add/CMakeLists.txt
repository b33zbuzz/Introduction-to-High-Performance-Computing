cmake_minimum_required(VERSION 3.24)
project(vectorisation VERSION 1.0 LANGUAGES CXX)

if(NOT DEFINED CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 20)
endif()
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_FLAGS_RELEASE "-g")
set(CMAKE_CXX_FLAGS_DEBUG "-g")

add_subdirectory(tests)
add_subdirectory(benchmarks)

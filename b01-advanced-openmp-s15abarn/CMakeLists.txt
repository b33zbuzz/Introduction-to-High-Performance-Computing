cmake_minimum_required (VERSION 3.20)
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
message(STATUS "CMAKE_MODULE_PATH: ${CMAKE_MODULE_PATH}")

project (b01_advanced_openmp LANGUAGES CXX)

set(project_libraries)

if(NOT DEFINED CMAKE_C_FLAGS)
  set(CMAKE_CXX_STANDARD 20)
endif()
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -Wall")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -Wall -g -ggdb")

find_package(OpenMP REQUIRED)
if ( OPENMP_FOUND )
  message(STATUS "OpenMP found, OpenMP_CXX_FLAGS: ${OpenMP_CXX_FLAGS}")
else()
  message(FATAL_ERROR "Unable to find OpenMP!")
endif()

include_directories(include)

add_subdirectory(tests)
add_subdirectory(benchmarks)
add_subdirectory(programs)

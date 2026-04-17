cmake_minimum_required(VERSION 3.21.0)
project(07_performance VERSION 1.0.0 LANGUAGES CXX)

# Honor already set CMAKE_CXX_STANDARD.
# Otherwise default to C++20
if(NOT DEFINED CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 20)
endif()
set(CMAKE_CXX_STANDARD_REQUIRED On)
set(CMAKE_CXX_EXTENSIONS Off)

set(Kokkos_ENABLE_COMPILER_WARNINGS "ON" CACHE BOOL "CMakeLists: Kokkos_ENABLE_COMPILER_WARNINGS" FORCE)
set(Kokkos_ENABLE_AGGRESSIVE_VECTORIZATION "ON" CACHE BOOL "CMakeLists: Kokkos_ENABLE_AGGRESSIVE_VECTORIZATION" FORCE)

add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/kokkos/kokkos ${CMAKE_CURRENT_BINARY_DIR}/thirdparty/kokkos/kokkos)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/kokkos/kokkos-kernels ${CMAKE_CURRENT_BINARY_DIR}/thirdparty/kokkos/kokkos-kernels)

#
# Git
#
# make the current git commit hash accessible from the program
execute_process(
  COMMAND git describe --always --dirty
  WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
  OUTPUT_VARIABLE GIT_COMMIT_HASH
  OUTPUT_STRIP_TRAILING_WHITESPACE
)
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/src/include/CMake_VERSION.hpp.in ${CMAKE_CURRENT_BINARY_DIR}/include/CMake_VERSION.hpp)

#
# daxpby
#
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/src/daxpby ${CMAKE_CURRENT_BINARY_DIR}/daxpby)
#
# dgemv
#
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/src/dgemv ${CMAKE_CURRENT_BINARY_DIR}/dgemv)
#
# dgemm_kokkos_kernels
#
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/src/dgemm ${CMAKE_CURRENT_BINARY_DIR}/dgemm)


cmake_minimum_required(VERSION 3.24)
project(busy)

enable_language(C)

find_package(MPI REQUIRED)

find_package(OpenMP REQUIRED)

set(CMAKE_C_FLAGS_RELEASE "-O2")
set(CMAKE_C_FLAGS_DEBUG "-g -ggdb")

# Add your executable
add_executable(busy busy.c)

target_link_libraries(busy PRIVATE MPI::MPI_C OpenMP::OpenMP_C)

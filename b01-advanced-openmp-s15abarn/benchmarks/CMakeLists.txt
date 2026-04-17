add_executable(benchmark_stencil_2d_5p benchmark_stencil_2d_5p.cpp)
target_include_directories(benchmark_stencil_2d_5p PRIVATE ${CMAKE_SOURCE_DIR}/benchmarks/include)
target_include_directories(benchmark_stencil_2d_5p PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(benchmark_stencil_2d_5p PRIVATE ${CMAKE_BINARY_DIR}/include)
target_link_libraries(benchmark_stencil_2d_5p PRIVATE OpenMP::OpenMP_CXX)

add_executable(benchmark_cg benchmark_cg.cpp)
target_include_directories(benchmark_cg PRIVATE ${CMAKE_SOURCE_DIR}/benchmarks/include)
target_include_directories(benchmark_cg PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(benchmark_cg PRIVATE ${CMAKE_BINARY_DIR}/include)
target_link_libraries(benchmark_cg PRIVATE OpenMP::OpenMP_CXX)


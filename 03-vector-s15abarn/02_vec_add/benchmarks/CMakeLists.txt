add_executable(benchmark_vec_add benchmark_vec_add.cpp ${CMAKE_SOURCE_DIR}/src/vec_add.cpp)
target_include_directories(benchmark_vec_add PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(benchmark_vec_add PRIVATE ${CMAKE_BINARY_DIR}/include)


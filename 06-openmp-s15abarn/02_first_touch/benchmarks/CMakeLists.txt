add_executable(benchmark_vec_add_plain benchmark_vec_add_plain.cpp ${CMAKE_SOURCE_DIR}/src/vec_add.cpp)
target_include_directories(benchmark_vec_add_plain PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(benchmark_vec_add_plain PRIVATE ${CMAKE_BINARY_DIR}/include)
target_link_libraries(benchmark_vec_add_plain PRIVATE OpenMP::OpenMP_CXX)

add_executable(benchmark_vec_add_first_touch benchmark_vec_add_first_touch.cpp ${CMAKE_SOURCE_DIR}/src/vec_add.cpp)
target_include_directories(benchmark_vec_add_first_touch PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(benchmark_vec_add_first_touch PRIVATE ${CMAKE_BINARY_DIR}/include)
target_link_libraries(benchmark_vec_add_first_touch PRIVATE OpenMP::OpenMP_CXX)

add_executable(benchmark_vec_add_coarse benchmark_vec_add_coarse.cpp ${CMAKE_SOURCE_DIR}/src/vec_add.cpp)
target_include_directories(benchmark_vec_add_coarse PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(benchmark_vec_add_coarse PRIVATE ${CMAKE_BINARY_DIR}/include)
target_link_libraries(benchmark_vec_add_coarse PRIVATE OpenMP::OpenMP_CXX)


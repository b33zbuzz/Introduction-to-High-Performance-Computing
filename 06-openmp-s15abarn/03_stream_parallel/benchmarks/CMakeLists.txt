add_executable(stream_benchmark stream_benchmark.cpp ${CMAKE_SOURCE_DIR}/src/stream.cpp)
target_include_directories(stream_benchmark PRIVATE ${CMAKE_SOURCE_DIR}/benchmarks/include)
target_include_directories(stream_benchmark PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(stream_benchmark PRIVATE ${CMAKE_BINARY_DIR}/include)
target_link_libraries(stream_benchmark PRIVATE OpenMP::OpenMP_CXX)


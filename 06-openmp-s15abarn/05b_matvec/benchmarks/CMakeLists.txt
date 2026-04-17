add_executable(matvec_benchmark matvec_benchmark.cpp ${CMAKE_SOURCE_DIR}/src/matvec.cpp)
target_include_directories(matvec_benchmark PRIVATE ${CMAKE_SOURCE_DIR}/benchmarks/include)
target_include_directories(matvec_benchmark PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(matvec_benchmark PRIVATE ${CMAKE_BINARY_DIR}/include)
target_link_libraries(matvec_benchmark PRIVATE OpenMP::OpenMP_CXX)

add_executable(matvec_benchmark_sequential matvec_benchmark.cpp ${CMAKE_SOURCE_DIR}/src/matvec.cpp)
target_include_directories(matvec_benchmark_sequential PRIVATE ${CMAKE_SOURCE_DIR}/benchmarks/include)
target_include_directories(matvec_benchmark_sequential PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(matvec_benchmark_sequential PRIVATE ${CMAKE_BINARY_DIR}/include)


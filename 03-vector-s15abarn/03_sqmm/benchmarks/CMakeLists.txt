add_executable(benchmark_sqmm benchmark_sqmm.cpp ${CMAKE_SOURCE_DIR}/src/mm.cpp)
target_include_directories(benchmark_sqmm PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(benchmark_sqmm PRIVATE ${CMAKE_BINARY_DIR}/include)

add_executable(benchmark_sqmm_ic benchmark_sqmm_ic.cpp ${CMAKE_SOURCE_DIR}/src/mm.cpp)
target_include_directories(benchmark_sqmm_ic PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(benchmark_sqmm_ic PRIVATE ${CMAKE_BINARY_DIR}/include)


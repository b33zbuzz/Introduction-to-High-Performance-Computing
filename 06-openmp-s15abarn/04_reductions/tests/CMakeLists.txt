add_executable(test_sqnorm_critical test_sqnorm_critical.cpp ${CMAKE_SOURCE_DIR}/src/vector_sqnorm.cpp)
target_include_directories(test_sqnorm_critical PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(test_sqnorm_critical PRIVATE ${CMAKE_SOURCE_DIR}/tests/include)
target_include_directories(test_sqnorm_critical PRIVATE ${CMAKE_BINARY_DIR}/include)
target_link_libraries(test_sqnorm_critical PRIVATE OpenMP::OpenMP_CXX)

add_executable(test_sqnorm_atomic test_sqnorm_atomic.cpp ${CMAKE_SOURCE_DIR}/src/vector_sqnorm.cpp)
target_include_directories(test_sqnorm_atomic PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(test_sqnorm_atomic PRIVATE ${CMAKE_SOURCE_DIR}/tests/include)
target_include_directories(test_sqnorm_atomic PRIVATE ${CMAKE_BINARY_DIR}/include)
target_link_libraries(test_sqnorm_atomic PRIVATE OpenMP::OpenMP_CXX)

add_executable(test_sqnorm_reduction test_sqnorm_reduction.cpp ${CMAKE_SOURCE_DIR}/src/vector_sqnorm.cpp)
target_include_directories(test_sqnorm_reduction PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(test_sqnorm_reduction PRIVATE ${CMAKE_SOURCE_DIR}/tests/include)
target_include_directories(test_sqnorm_reduction PRIVATE ${CMAKE_BINARY_DIR}/include)
target_link_libraries(test_sqnorm_reduction PRIVATE OpenMP::OpenMP_CXX)


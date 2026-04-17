add_executable(test_sqmm test_sqmm.cpp ${CMAKE_SOURCE_DIR}/src/mm.cpp)
target_include_directories(test_sqmm PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(test_sqmm PRIVATE ${CMAKE_SOURCE_DIR}/tests/include)
target_include_directories(test_sqmm PRIVATE ${CMAKE_BINARY_DIR}/include)

add_executable(test_sqmm_ic test_sqmm_ic.cpp ${CMAKE_SOURCE_DIR}/src/mm.cpp)
target_include_directories(test_sqmm_ic PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(test_sqmm_ic PRIVATE ${CMAKE_SOURCE_DIR}/tests/include)
target_include_directories(test_sqmm_ic PRIVATE ${CMAKE_BINARY_DIR}/include)


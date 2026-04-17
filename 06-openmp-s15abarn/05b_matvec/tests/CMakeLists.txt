add_executable(test_matvec_naive test_matvec_naive.cpp ${CMAKE_SOURCE_DIR}/src/matvec.cpp)
target_include_directories(test_matvec_naive PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(test_matvec_naive PRIVATE ${CMAKE_SOURCE_DIR}/tests/include)
target_include_directories(test_matvec_naive PRIVATE ${CMAKE_BINARY_DIR}/include)
target_link_libraries(test_matvec_naive PRIVATE OpenMP::OpenMP_CXX)

add_executable(test_matvec_tmp test_matvec_tmp.cpp ${CMAKE_SOURCE_DIR}/src/matvec.cpp)
target_include_directories(test_matvec_tmp PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(test_matvec_tmp PRIVATE ${CMAKE_SOURCE_DIR}/tests/include)
target_include_directories(test_matvec_tmp PRIVATE ${CMAKE_BINARY_DIR}/include)
target_link_libraries(test_matvec_tmp PRIVATE OpenMP::OpenMP_CXX)


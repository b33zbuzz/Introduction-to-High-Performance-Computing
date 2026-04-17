add_executable(test_vec_add test_vec_add.cpp ${CMAKE_SOURCE_DIR}/src/vec_add.cpp)
target_include_directories(test_vec_add PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(test_vec_add PRIVATE ${CMAKE_SOURCE_DIR}/tests/include)
target_include_directories(test_vec_add PRIVATE ${CMAKE_BINARY_DIR}/include)
target_link_libraries(test_vec_add PRIVATE OpenMP::OpenMP_CXX)

add_executable(test_vec_add_coarse test_vec_add_coarse.cpp ${CMAKE_SOURCE_DIR}/src/vec_add.cpp)
target_include_directories(test_vec_add_coarse PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(test_vec_add_coarse PRIVATE ${CMAKE_SOURCE_DIR}/tests/include)
target_include_directories(test_vec_add_coarse PRIVATE ${CMAKE_BINARY_DIR}/include)
target_link_libraries(test_vec_add_coarse PRIVATE OpenMP::OpenMP_CXX)


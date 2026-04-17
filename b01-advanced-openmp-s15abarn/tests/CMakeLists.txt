add_executable(openmp_work_test openmp_work_test.cpp)
target_include_directories(openmp_work_test PRIVATE ${CMAKE_SOURCE_DIR}/tests/include)
target_link_libraries(openmp_work_test PRIVATE OpenMP::OpenMP_CXX)

add_executable(test_stencil_2d test_stencil_2d.cpp)
target_include_directories(test_stencil_2d PRIVATE ${CMAKE_SOURCE_DIR}/tests/include)
target_link_libraries(test_stencil_2d PRIVATE OpenMP::OpenMP_CXX)


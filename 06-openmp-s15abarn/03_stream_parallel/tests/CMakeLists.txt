add_executable(test_copy test_copy.cpp ${CMAKE_SOURCE_DIR}/src/stream.cpp)
target_include_directories(test_copy PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(test_copy PRIVATE ${CMAKE_SOURCE_DIR}/tests/include)
target_include_directories(test_copy PRIVATE ${CMAKE_BINARY_DIR}/include)
target_link_libraries(test_copy PRIVATE OpenMP::OpenMP_CXX)

add_executable(test_scale test_scale.cpp ${CMAKE_SOURCE_DIR}/src/stream.cpp)
target_include_directories(test_scale PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(test_scale PRIVATE ${CMAKE_SOURCE_DIR}/tests/include)
target_include_directories(test_scale PRIVATE ${CMAKE_BINARY_DIR}/include)
target_link_libraries(test_scale PRIVATE OpenMP::OpenMP_CXX)

add_executable(test_add test_add.cpp ${CMAKE_SOURCE_DIR}/src/stream.cpp)
target_include_directories(test_add PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(test_add PRIVATE ${CMAKE_SOURCE_DIR}/tests/include)
target_include_directories(test_add PRIVATE ${CMAKE_BINARY_DIR}/include)
target_link_libraries(test_add PRIVATE OpenMP::OpenMP_CXX)

add_executable(test_triad test_triad.cpp ${CMAKE_SOURCE_DIR}/src/stream.cpp)
target_include_directories(test_triad PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(test_triad PRIVATE ${CMAKE_SOURCE_DIR}/tests/include)
target_include_directories(test_triad PRIVATE ${CMAKE_BINARY_DIR}/include)
target_link_libraries(test_triad PRIVATE OpenMP::OpenMP_CXX)


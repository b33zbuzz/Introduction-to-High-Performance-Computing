add_executable(dgemm_naive dgemm_naive.cpp)
target_link_libraries(dgemm_naive Kokkos::kokkos)

add_executable(dgemm_md dgemm_md.cpp)
target_link_libraries(dgemm_md Kokkos::kokkos)

add_executable(dgemm_loop_interchange dgemm_loop_interchange.cpp)
target_link_libraries(dgemm_loop_interchange Kokkos::kokkos)

add_executable(dgemm_kokkos_kernels dgemm_kokkos_kernels.cpp)
target_link_libraries(dgemm_kokkos_kernels Kokkos::kokkos Kokkos::kokkoskernels)

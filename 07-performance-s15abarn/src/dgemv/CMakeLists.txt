add_executable(dgemv dgemv.cpp)
target_link_libraries(dgemv Kokkos::kokkos)

add_executable(dgemv_kokkos_kernels dgemv_kokkos_kernels.cpp)
target_link_libraries(dgemv_kokkos_kernels Kokkos::kokkos Kokkos::kokkoskernels)


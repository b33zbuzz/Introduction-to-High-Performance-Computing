add_executable(daxpby daxpby.cpp)
target_link_libraries(daxpby Kokkos::kokkos)

add_executable(daxpby_kokkos_kernels daxpby_kokkos_kernels.cpp)
target_link_libraries(daxpby_kokkos_kernels Kokkos::kokkos Kokkos::kokkoskernels)


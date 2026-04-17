#include <Kokkos_Core.hpp>
#include <vector>
#include <cstdio>
#include <cmath>

using real_t = double;
using vec_view_t = Kokkos::View<real_t*, Kokkos::MemoryTraits<Kokkos::Restrict>>;
using matrix_view_t = Kokkos::View<real_t**, Kokkos::MemoryTraits<Kokkos::Restrict>>;

template <typename FT, typename VT, typename MT>
void gemv(const FT alpha, const MT A, const VT x, const FT beta, VT y)
{
  const int n = y.extent(0);
  Kokkos::parallel_for(
    "gemv",
    n,
    KOKKOS_LAMBDA(const int i){
      FT sum = 0.0;
      for(int j = 0; j < n; ++j){
        sum += A(i,j)*x(j);
      }
      y[i] = alpha*sum + beta*y[i];
    }
  );
} 

int main(int argc, char **argv)
{
  Kokkos::initialize(argc, argv);
  {
    Kokkos::Timer timer;
    double time0, time1;

    using real_t = double;

    const real_t alpha = 0.25;
    const real_t beta = 0.77;

    const std::vector<int> Ns = {1<<7, 1<<8, 1<<9, 1<<10, 1<<11, 1<<12, 1<<13, 1<<14, 1<<15};

    printf("%22s %11s %11s %10s %8s %11s %11s %11s %11s\n", 
           "kernel", "size", "wset", "niter", "timing", "gb", "gbs", "gflop", "gflops");
    for( const auto n : Ns ){
      // need manual first-touch initialisation to ensure good performance on multi-NUMA CPU
      // systems
      matrix_view_t A(Kokkos::view_alloc("A", Kokkos::WithoutInitializing), n, n);
      vec_view_t x(Kokkos::view_alloc("x", Kokkos::WithoutInitializing), n);
      vec_view_t y(Kokkos::view_alloc("y", Kokkos::WithoutInitializing), n);

      Kokkos::parallel_for(
        n,
        KOKKOS_LAMBDA(const int i){
          x[i] = 1.0;
          y[i] = 2.0;
          for(int j = 0; j < n; ++j){
            A(i,j) = i+j;
          }
        }
      );
      
      // one warmpup 
      gemv(alpha, A, x, beta, y);
      Kokkos::fence();
      // time a single iteration
      timer.reset();
      gemv(alpha, A, x, beta, y);
      Kokkos::fence();
      time0 = timer.seconds();
      
      // run for around 2 seconds or at least 2 iterations
      const size_t niter = 2 + static_cast<size_t>(std::floor(2.0/time0)); 
      
      // benchmark 
      timer.reset();
      for( size_t i = 0; i < niter; ++i){
        gemv(alpha, A, x, beta, y);
        Kokkos::fence();
      }
      time1 = timer.seconds();
      
      // y = alpha*A*x + beta*y
      // A --> read n^2 elements
      // x --> read n elements
      // y --> read n, write n
      const double dniter = static_cast<double>(niter);
      const double dn = static_cast<double>(n);
      // working set size: two vectors, one matrix
      const double gbytes = dn*(2 + dn)*1.e-9*sizeof(double);

      // n times  beta* and alpha* -> 2*n
      // n multiplications, n additions for A*x, per element of y -> 2n^2
      const double gflops = 1.e-9*dn*(2 + 2*dn)*dniter;
      
      printf("%22s %11lu %11.3e %10lu %8.3f %11.3e %11.3e %11.3e %11.3e\n", 
             "dgemv", n, gbytes, niter, time1, gbytes*dniter, gbytes*dniter/time1, gflops, gflops/time1);
      fflush(stdout); 
    }
  }
  Kokkos::finalize();

  return 0;
}

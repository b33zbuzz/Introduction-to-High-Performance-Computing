#include <Kokkos_Core.hpp>
#include <KokkosBlas3_gemm.hpp>
#include <Kokkos_SIMD.hpp>
#include <vector>
#include <cstdio>
#include <cmath>

using real_t = double;
using matrix_view_t = Kokkos::View<real_t**, Kokkos::MemoryTraits<Kokkos::Restrict>>;

int main(int argc, char **argv)
{
  Kokkos::initialize(argc, argv);
  
  {
    Kokkos::Timer timer;
    double time0, time1;

    const real_t alpha = 1.22;
    const real_t beta = 0.77;
    const char trans = 'N';

    const std::vector<int> Ns = {1<<6, 1<<7, 1<<8, 1<<9, 1<<10, 1<<11, 1<<12, 1<<13, 1<<14};

    printf("%22s %11s %11s %10s %8s %11s %11s %11s %11s\n", 
           "kernel", "size", "wset", "niter", "timing", "gb", "gbs", "gflop", "gflops");
    for( const auto n : Ns ){
      // on CPU need to create views without initialisation to first-touch
      // initialise manually below
      matrix_view_t A(Kokkos::view_alloc(Kokkos::WithoutInitializing,"A"),n,n);
      matrix_view_t B(Kokkos::view_alloc(Kokkos::WithoutInitializing,"B"),n,n);
      matrix_view_t C(Kokkos::view_alloc(Kokkos::WithoutInitializing,"C"),n,n);

      // attempt reasonable first-touch initialisation at least for A and C
      Kokkos::parallel_for("init",
          n,
          KOKKOS_LAMBDA(const int i){
            for(size_t j = 0; j < n; ++j){
              A(i,j) = i + j;
              B(i,j) = 2*i + 2*j;
              C(i,j) = 3*i + 3*j;
            }
          }
      );

      // warmup
      KokkosBlas::gemm(&trans, &trans, alpha, A, B, beta, C);
      Kokkos::fence();
      // benchmark single iteration
      timer.reset();
      KokkosBlas::gemm(&trans, &trans, alpha, A, B, beta, C);
      Kokkos::fence();
      time0 = timer.seconds();

      // try to run for about two seconds or at least two iterations
      const size_t niter = 2 + static_cast<size_t>(std::floor(2.0/time0));

      // benchmark
      timer.reset();
      for( size_t i = 0; i < niter; ++i){
        KokkosBlas::gemm(&trans, &trans, alpha, A, B, beta, C);
        Kokkos::fence();
      }
      time1 = timer.seconds();

      // C = alpha*A*B + beta*C
      //
      // C --> n^2 output
      // A,B & C --> 3*n^2 input
      const double dniter = static_cast<double>(niter);
      const double dn = static_cast<double>(n);
      // working set size: three matrices
      const double gbytes = 3*sizeof(double)*1.e-9*dn*dn;
      // mem movement: three matrices input, one matrix output
      const double mem_gbytes = 4*sizeof(double)*1.e-9*dn*dn*dniter;
      // alpha*, beta* -> 2*n^2 multiplications
      // (beta*C) + (alpha*A*B) -> n^2 additions
      // A*B -> n*n^2 multiplications, n*n^2 additions
      const double gflops = dniter*1.e-9*dn*dn*(2 + 1 + 2*dn);
      
      printf("%22s %11lu %11.3e %10lu %8.3f %11.3e %11.3e %11.3e %11.3e\n", 
             "dgemm_kokkos_kernels", n, gbytes, niter, time1, mem_gbytes, mem_gbytes/time1, gflops, gflops/time1);
      fflush(stdout); 
    }
  }
  Kokkos::finalize();

  return 0;
}

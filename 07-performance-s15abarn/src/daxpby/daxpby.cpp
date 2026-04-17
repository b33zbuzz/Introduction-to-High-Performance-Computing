#include <Kokkos_Core.hpp>
#include <vector>
#include <cstdio>

template <typename FT, typename VT>
void axpby(FT alpha, const VT x, const FT beta, VT y)
{
  Kokkos::parallel_for(
    "axpby",
    x.extent(0),
    KOKKOS_LAMBDA(const size_t i){
      y[i] = alpha*x[i] + beta*y[i];
    }
  );
} 

using real_t = double;
using view_t = Kokkos::View<real_t*, Kokkos::MemoryTraits<Kokkos::Restrict>>;

int main(int argc, char **argv)
{
  Kokkos::initialize(argc, argv);
  
  {
    Kokkos::Timer timer;
    double time1,time0;

    const double alpha = 0.25;
    const double beta = 0.77;

    const std::vector<size_t> Ns = {1ul<<9, 1ul<<13, 1ul<<16, 1ul<<19,
                                    1ul<<21, 1ul<<23, 1ul<<25, 1ul<<27, 
                                    1ul<<29, 1ul<<30};

    printf("%22s %11s %11s %10s %8s %11s %11s %11s %11s\n", 
           "kernel", "size", "wset", "niter", "timing", "gb", "gbs", "gflop", "gflops");
    for( const size_t n : Ns ){
      // on CPU need to create views without initialisation to first-touch
      // initialise below
      view_t x(Kokkos::view_alloc(Kokkos::WithoutInitializing,"x"), n);
      view_t y(Kokkos::view_alloc(Kokkos::WithoutInitializing,"y"), n);

      // first-touch initialisation
      Kokkos::parallel_for("init",
        x.extent(0),
        KOKKOS_LAMBDA(const size_t i){
          x[i] = 1.0;
          y[i] = 2.0;
        }
      );
      
      // warmup  
      axpby(alpha, x, beta, y);
      Kokkos::fence();

      // time a single iteration
      timer.reset();
      axpby(alpha, x, beta, y);
      Kokkos::fence();
      time0 = timer.seconds();

      // run for about 2 seconds or at least two iterations
      const size_t niter  = 2 + static_cast<size_t>(std::floor(2.0/time0));

      // benchmark
      timer.reset();
      for( size_t i = 0; i < niter; ++i){
        axpby(alpha, x, beta, y);
        Kokkos::fence();
      }
      time1 = timer.seconds();
      
      // y = alpha*x + beta*y
      // --> x, y: read n elements -> 2*n
      // --> y: write n elements -> n
      const double dniter = static_cast<double>(niter);
      const double dn = static_cast<double>(n);
      // working set size: 3 vectors
      const double gbytes = 3*1.e-9*dn*sizeof(double);
      // two multiplications and one addition
      const double gflops = 3*1.e-9*dniter*dn;
      
      printf("%22s %11lu %11.3e %10lu %8.3f %11.3e %11.3e %11.3e %11.3e\n", 
             "daxpby", n, gbytes, niter, time1, gbytes*dniter, gbytes*dniter/time1, gflops, gflops/time1);
      fflush(stdout);
    }
  }

  Kokkos::finalize();

  return 0;
}

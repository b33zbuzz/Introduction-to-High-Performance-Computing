#include "vector_sqnorm.hpp"
#include "utils.hpp"
#include "stopwatch.hpp"
#include "cmdargs.hpp"

#include <cstdio>
#include <cstdlib>
#include <limits>

int
main(int argc, char **argv)
{
  cmdargs Args(&argc, &argv, "vector_sqnorm_benchmark");
  if(Args.parse_rval != 0)
    exit(1);

  Stopwatch timer;

  // header for output
  printf("%10s %12s %12s %10s %12s %12s\n", "impl", "n", "KiB", "niter", "tperiter", "gb_s");

  const size_t min_size = 4;
  const size_t n_test_base = (1lu<<20);

  for( auto impl : {SQNORM_CRITICAL, SQNORM_ATOMIC, SQNORM_REDUCTION} ){
    const size_t max_size = (impl == SQNORM_CRITICAL || impl == SQNORM_ATOMIC) ? (1lu<<21) : (1lu<<31); 
    for (size_t n = min_size; n <= max_size; n *= 2)
    {
      if(n > Args.max_size) break;

      double *x;
      check_alloc(x, n * sizeof(double));

      fill_deterministic_parallel(x, n);

      // we need to perform a sufficient number of iterations to do a first timing
      // of the kernel
      double sqnorm = 0;
      const size_t n_test = 1 + n_test_base / n;
      timer.start();
      if( impl == SQNORM_CRITICAL ){
        for(size_t i = 0; i < n_test; ++i)
        {
          sqnorm += vector_sqnorm_critical(x,n);
        }
      } else if ( impl == SQNORM_ATOMIC ){
        for(size_t i = 0; i < n_test; ++i)
        {
          sqnorm += vector_sqnorm_atomic(x,n);
        }
      } else {
        for(size_t i = 0; i < n_test; ++i)
        {
          sqnorm += vector_sqnorm_reduction(x,n);
        }
      }
      timer.stop();

      // based on this timing we then perform n_iter benchmark iterations
      // running for at least 0.2 seconds (or doing at least 2 iterations)
      const double t_est = timer.elapsed() / n_test;
      const size_t n_iter = 2 + size_t(0.2 / t_est);
      sqnorm = 0.0;
      timer.start();
      if( impl == SQNORM_CRITICAL ){
        for(size_t i = 0; i < n_iter; ++i)
        {
          sqnorm += vector_sqnorm_critical(x,n);
        }
      } else if ( impl == SQNORM_ATOMIC ){
        for(size_t i = 0; i < n_iter; ++i)
        {
          sqnorm += vector_sqnorm_atomic(x,n);
        }
      } else {
        for(size_t i = 0; i < n_iter; ++i)
        {
          sqnorm += vector_sqnorm_reduction(x,n);
        }
      }
      timer.stop();
      const double elapsed = timer.elapsed();
  
      // prevent compiler from removing loop
      if(sqnorm < std::numeric_limits<double>::epsilon()) break;
  
      printf(
        "%10s %12lu %.6e %10lu %.6e %.6e\n",
        sqnorm_impl_string(impl).c_str(),
        n,
        double(n) * sizeof(double) / 1024,
        n_iter,
        elapsed / n_iter,
        double(n) * sizeof(double) * n_iter * 1.0e-9 / elapsed
      );
      fflush(stdout);

      free(x);
    } // loop over vector length
  } // loop over impl

  return 0;
}

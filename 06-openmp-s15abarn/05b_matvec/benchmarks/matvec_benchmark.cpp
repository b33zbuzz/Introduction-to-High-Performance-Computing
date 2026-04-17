#include "matvec.hpp"
#include "matrix.hpp"
#include "utils.hpp"
#include "stopwatch.hpp"
#include "cmdargs.hpp"

#include <cstdio>
#include <cstdlib>
#include <limits>

int
main(int argc, char **argv)
{
  cmdargs Args(&argc, &argv, "matvec_benchmark");
  if(Args.parse_rval != 0)
    exit(1);

  Stopwatch timer;

  // header for output
  printf("%8s %8s %12s %10s %12s %12s\n", "impl", "n", "KiB", "niter", "tperiter", "gflop_s");

  const size_t min_size = 4;
  const size_t max_size = (1lu << 16);
  const size_t n_test_base = (1lu<<24);

  for( auto impl : {MATVEC_NAIVE, MATVEC_TMP} ){
    for (size_t n = min_size; n <= max_size; n *= 2)
    {
      if(n > Args.max_size) break;

      double *x, *y;
      check_alloc(x, n * sizeof(double));
      check_alloc(y, n * sizeof(double));

      fill_deterministic(x, n);
      fill_deterministic(y, n);

      Matrix<double> A(n,n);
      A.fill_deterministic_parallel();

      // we need to perform a sufficient number of iterations to do a first timing
      // of the kernel
      const size_t n_test = 1 + n_test_base / (n*n);
      timer.start();
        if( impl == MATVEC_NAIVE ){
          for(size_t i = 0; i < n_test; ++i)
          {
            matvec_naive(y,A,x);
          }
        } else {
          for(size_t i = 0; i < n_test; ++i)
          {
            matvec_tmp(y,A,x);
          }
        }
      timer.stop();

      // based on this timing we then perform n_iter benchmark iterations
      // running for at least 0.2 seconds (or doing at least 2 iterations)
      const double t_est = timer.elapsed() / n_test;
      const size_t n_iter = 2 + size_t(0.2 / t_est);
      timer.start();
        if( impl == MATVEC_NAIVE ){
          for(size_t i = 0; i < n_iter; ++i)
          {
            matvec_naive(y,A,x);
          }
        } else {
          for(size_t i = 0; i < n_iter; ++i)
          {
            matvec_tmp(y,A,x);
          }
        }
      timer.stop();
      const double elapsed = timer.elapsed();
  
      // prevent compiler from removing loop
      if(y[3] < std::numeric_limits<double>::epsilon()) break;
  
      printf(
        "%8s %8lu %.6e %10lu %.6e %.6e\n",
        impl == MATVEC_NAIVE ? "naive" : "tmp",
        n,
        double(2*n + (n*n)) * sizeof(double) / 1024,
        n_iter,
        elapsed / n_iter,
        2.0 * double(n*n) * n_iter * 1.0e-9 / elapsed
      );
      fflush(stdout);

      free(x);
      free(y);
    } // loop over vector length
  } // loop over impl

  return 0;
}

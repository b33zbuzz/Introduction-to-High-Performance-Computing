#include "vec_add.hpp"
#include "utils.hpp"
#include "stopwatch.hpp"

#include <cstdio>

int main(int argc, char ** argv)
{
  Stopwatch timer;

  // header for output
  printf("%16s %12s %10s %12s %12s\n",
         "n",
         "MiB",
         "niter",
         "tperelem",
         "gb_s");

  const size_t min_size = (1lu<<8);
  const size_t max_size = (1lu<<32);
  const size_t n_test_base = 32768;
  const size_t n_threshold = 16384;

  for(size_t n = min_size; n < max_size; n *= 2){
    float * a, *b, *c;
    check_alloc(a, n*sizeof(float));
    check_alloc(b, n*sizeof(float));
    check_alloc(c, n*sizeof(float));
    fill_deterministic_parallel(a, n);
    fill_deterministic_parallel(b, n);
    fill_deterministic_parallel(c, n);

    // we begin by testing how many iterations we might need to run for 0.2 seconds
    // by running a number of test iterations modulated by the size of the vector
    const size_t n_test = 1 + n_test_base / n;
    timer.start();
      #pragma omp parallel
      {
        for(size_t i = 0; i < n_test; ++i)
	{
	  vec_add_f_coarse(c,a,b,n);
	}
      }
    timer.stop();
    const double t_est = timer.elapsed() / n_test;
    const size_t niter = 2 + size_t(0.2 / t_est);
    // run benchmark
    timer.start();
      for(size_t i = 0; i < niter; ++i){
        vec_add_f_coarse(c,a,b,n);
      }
    timer.stop();
    // prevent a smart compiler from removing the calculation
    if(c[0] < 0) break;
    double elapsed = timer.elapsed();

    printf("%16lu %.6e %10lu %.6e %.6e\n", 
           n, 
           double(3*n*sizeof(float))/(1<<20),
           niter,
           elapsed/niter/n, 
           double(3*n*sizeof(float))*niter*1.e-9/elapsed);
    fflush(stdout);

    free(a);
    free(b);
    free(c);
  }


  return 0;
}

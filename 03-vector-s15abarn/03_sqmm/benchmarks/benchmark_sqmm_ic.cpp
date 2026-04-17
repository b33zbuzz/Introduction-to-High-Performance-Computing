#include "matrix.hpp"
#include "mm.hpp"
#include "utils.hpp"
#include "stopwatch.hpp"

#include <cstdio>

int main(int argc, char ** argv)
{
  const int niter_base = 1<<30;

  Stopwatch timer;

  // header for output
  printf("%5s %12s %10s %12s %12s\n", 
         "n",
         "MiB",
         "niter",
         "tperflop",
         "gflop_s");

  for(size_t n = 2; n < (1lu<<12); n <<= 1){
    // matrix multiplication scales like n^3 so we scale the number of iterations
    // inversely to that
    int niter = 1 + niter_base / (n*n*n);
    Matrix<float> C(n), B(n), A(n);

    // fill the caches once
    sqmm_ic(C,A,B);

    // benchmark
    timer.start();
    for(int i = 0; i < niter; ++i){
      sqmm_ic(C,A,B);
    }
    timer.stop();
    double elapsed = timer.elapsed();

    printf("%5lu %.6e %10d %.6e %.6e\n", 
           n, 
           double(3*n*n*sizeof(float))/(1lu<<20),
           niter,
           elapsed/niter/n/n/n/2, 
           double(2*n*n*n)*niter*1.0e-9/elapsed);
    fflush(stdout);
  }

  return 0;
}

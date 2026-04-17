#include "vec_add.hpp"
#include "utils.hpp"
#include "stopwatch.hpp"

#include <cstdio>

int main(int argc, char ** argv)
{
  const int niter_base = 1<<29;

  Stopwatch timer;

  // header for output
  printf("%16s %12s %10s %12s %12s\n",
         "n",
         "MiB",
         "niter",
         "tperelem",
         "gb_s");

  for(size_t n = (1lu<<8); n < (1lu<<32); n <<= 1){
    // vector addition scales linearly so we reduce the number of iterations inversely to n
    const int niter = 2 + niter_base / n;

    float * a, *b, *c;
    check_alloc(a, n*sizeof(float));
    check_alloc(b, n*sizeof(float));
    check_alloc(c, n*sizeof(float));
    fill_deterministic(a, n);
    fill_deterministic(b, n);
    fill_deterministic(c, n);

    // fill the caches once
    vec_add_f(c,a,b,n);

    // run benchmark
    timer.start();
    for(int i = 0; i < niter; ++i){
      vec_add_f(c,a,b,n);
    }
    timer.stop();
    // prevent a smart compiler from removing the calculation
    if(c[0] < 0) break;
    double elapsed = timer.elapsed();


    printf("%16lu %.6e %10d %.6e %.6e\n", 
           n, 
           double(3*n*sizeof(float))/(1lu<<20),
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

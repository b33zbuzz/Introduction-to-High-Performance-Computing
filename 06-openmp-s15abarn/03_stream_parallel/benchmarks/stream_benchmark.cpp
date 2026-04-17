#include "stream.hpp"
#include "utils.hpp"
#include "stopwatch.hpp"
#include "cmdargs.hpp"

#include <cstdio>
#include <cstdlib>

int
main(int argc, char **argv)
{
  cmdargs Args(&argc, &argv, "stream_benchmark");
  if(Args.parse_rval != 0)
    exit(1);

  Stopwatch timer;

  // header for output
  printf("%8s %12s %12s %10s %12s %12s\n", "kernel", "n", "KiB", "niter", "tperiter", "gb_s");

  const size_t min_size = 4;
  const size_t max_size = (1lu << 30);
  const size_t n_test_base = 32768;
  const size_t n_threshold = 16384;

  for (size_t n = 4; n < max_size; n *= 2)
  {
    if(n > Args.max_size) break;

    double *a, *b, *c;
    check_alloc(a, n * sizeof(double));
    check_alloc(b, n * sizeof(double));
    check_alloc(c, n * sizeof(double));

    fill_deterministic_parallel(a, n);
    fill_deterministic_parallel(b, n);
    fill_deterministic_parallel(c, n);

    // we use the copy kernel to estimate the number of iterations required
    const size_t n_test = 1 + n_test_base / n;
    timer.start();
      for(size_t i = 0; i < n_test; ++i)
      {
        copy(c, a, n);
      }
    timer.stop();
    const double t_est = timer.elapsed() / n_test;
    const size_t n_iter = 2 + size_t(0.2 / t_est);

    size_t mem_factor = 2;

    // benchmark
    switch(Args.kernel)
    {
      case KernelType::copy:
        mem_factor = 2;
        // fill the caches once
          copy(c, a, n);
        timer.start();
        #pragma omp parallel
        {
          for (size_t i = 0; i < n_iter; ++i)
          {
            copy(c, a, n);
          }
        }
        timer.stop();
        break;
      case KernelType::scale:
        mem_factor = 2;
        // fill the caches once
          scale(c, a, 0.23459, n);
        timer.start();
        #pragma omp parallel
        {
          for (size_t i = 0; i < n_iter; ++i)
          {
            scale(c, a, 0.23459, n);
          }
        }
        timer.stop();
        break;
      case KernelType::add:
        mem_factor = 3;
        // fill the caches once
          add(c, a, b, n);
        timer.start();
        #pragma omp parallel
        {
          for (size_t i = 0; i < n_iter; ++i)
          {
            add(c, a, b, n);
          }
        }
        timer.stop();
        break;
      case KernelType::triad:
        // fill the caches once
          triad(c, a, b, 0.12230, n);
        mem_factor = 3;
        timer.start();
        #pragma omp parallel
        {
          for (size_t i = 0; i < n_iter; ++i)
          {
            triad(c, a, b, 0.12230, n);
          }
        }
        timer.stop();
        break;
      default:
        exit(1);
        break;
    }
    double elapsed = timer.elapsed();

    // prevent compiler loop removal
    if(c[3] < 0 || a[3] < 0 || b[3] < 0) break;

    printf(
      "%8s %12lu %.6e %10lu %.6e %.6e\n",
      kernelTypeToString(Args.kernel).c_str(),
      n,
      double(mem_factor * n * sizeof(double)) / 1024,
      n_iter,
      elapsed / n_iter,
      double(mem_factor * n * sizeof(double)) * n_iter * 1.0e-9 / elapsed
    );
    fflush(stdout);

    free(a);
    free(b);
    free(c);
  }

  return 0;
}

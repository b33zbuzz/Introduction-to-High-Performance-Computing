#include "stream.hpp"
#include "utils.hpp"
#include "stopwatch.hpp"
#include "cmdargs.hpp"

#include <cstdlib>

// whatever you prefer
#include <iostream>
#include <cstdio>

int
main(int argc, char **argv)
{
  // parse the command line arguments
  cmdargs Args(&argc, &argv, "stream_benchmark");
  if(Args.parse_rval != 0)
    exit(1);

  Stopwatch timer;

  // TODO: print a formatted header to 'stdout' as specified in the problem sheet
  //printf(...);
  //std::cout << "\n";


  // loop over different vector sizes
  const size_t max_n = 1lu << 30;
  for (size_t n = 4; n < max_n; n *= 2)
  {
    // TODO: compute a suitable number of iterations for the current vector size
    // assuming that the value for the 'copy' kernel is appropriate for
    // all other kernels
    const size_t niter = 2 + ...;

    if(n > Args.max_size) break;

    // allocate memory for arrays
    double *a, *b, *c;
    check_alloc(a, n * sizeof(double));
    check_alloc(b, n * sizeof(double));
    check_alloc(c, n * sizeof(double));

    // fill vectors with numbers
    fill_deterministic(a, n);
    fill_deterministic(b, n);
    fill_deterministic(c, n);

    // benchmark kernel chosen via command-line
    switch(Args.kernel)
    {
      case KernelType::copy:
        // fill the caches once
        copy(c, a, n);
        timer.start();
        for (size_t i = 0; i < niter; ++i)
        {
          copy(c, a, n);
        }
        timer.stop();
        break;
      case KernelType::scale:
        // fill the caches once
        scale(c, a, 0.23459, n);
        timer.start();
        for (size_t i = 0; i < niter; ++i)
        {
          scale(c, a, 0.23459, n);
        }
        timer.stop();
        break;
      case KernelType::add:
        // fill the caches once
        add(c, a, b, n);
        timer.start();
        for (size_t i = 0; i < niter; ++i)
        {
          add(c, a, b, n);
        }
        timer.stop();
        break;
      case KernelType::triad:
        // fill the caches once
        triad(c, a, b, 0.12230, n);
        timer.start();
        for (size_t i = 0; i < niter; ++i)
        {
          triad(c, a, b, 0.12230, n);
        }
        timer.stop();
        break;
      default:
        exit(1);
        break;
    }
    // extract time measurement from stopwatch
    const double elapsed = timer.elapsed();

    // prevent a smart compiler from optimising away the benchmark itself
    // by referencing the results and dumping them to 'stderr'
    fprintf(stderr, "prevent compiler loop removal c[3] a[3] b[3]: %f %f %f\n", c[3], a[3], b[3]);

    // TODO: formatted output of benchmark result to 'stdout' 
    // printf();
    // std::cout << ...;
    // flush 'stdout' so the output can be seen immediately in the log file
    fflush(stdout);

    // free memory for arrays
    free(a);
    free(b);
    free(c);
  }

  return 0;
}

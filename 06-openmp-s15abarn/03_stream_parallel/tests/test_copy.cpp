#include "stream.hpp"
#include "utils.hpp"

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

TEST_CASE("test vector copy"){
  const size_t n = 1e3;
  const double factor = 0.8812812;

  double *a, *b;

  check_alloc(a, n*sizeof(double));
  check_alloc(b, n*sizeof(double));

  fill_deterministic_parallel(a, n, factor);
#pragma omp parallel
  {
    copy(b, a, n);
  }
  for(size_t i = 0; i < n; ++i){
    CHECK(b[i] == doctest::Approx(factor * double(i+1)).epsilon(1.e-12));
  }

  free(a);
  free(b);
}


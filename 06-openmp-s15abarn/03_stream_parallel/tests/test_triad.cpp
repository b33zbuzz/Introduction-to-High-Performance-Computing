#include "stream.hpp"
#include "utils.hpp"

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

TEST_CASE("test vector triad"){
  const size_t n = 1e3;
  const double f1 = 0.191881271;
  const double f2 = 0.8891291;

  double *a, *b, *c;

  check_alloc(a, n*sizeof(double));
  check_alloc(b, n*sizeof(double));
  check_alloc(c, n*sizeof(double));

  fill_deterministic_parallel(a, n, f1);
  fill_deterministic_parallel(b, n, f2);

  const double alpha = 0.9876;

#pragma omp parallel
  {
    triad(c, a, b, alpha, n);
  }
  for(size_t i = 0; i < n; ++i){
    CHECK(c[i] == doctest::Approx((f1 + alpha*f2) * double(i+1)).epsilon(1.e-12));
  }

  free(a);
  free(b);
  free(c);
}


#include "matvec.hpp"
#include "matrix.hpp"
#include "utils.hpp"

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

TEST_CASE("test matvec naive"){
  const size_t n = 128;
  const double f1 = 0.191881271;
  const double f2 = 0.474197499;

  double *x, *y, *test;

  check_alloc(x, n*sizeof(double));
  check_alloc(y, n*sizeof(double));
  check_alloc(test, n*sizeof(double));

  fill_deterministic_parallel(x, n, f1);
  fill_deterministic_parallel(y, n, f2);

  Matrix<double> M(n);
  M.fill_deterministic_parallel();

  for(size_t i = 0; i < n; ++i){
    test[i] = 0;
    for(size_t j = 0; j < n; ++j){
      test[i] += M(i,j) * x[j];
    }
  }

#pragma omp parallel
  {
    matvec_naive(y, M, x);
  }

  for(size_t i = 0; i < n; ++i){
    CHECK(y[i] == doctest::Approx(test[i]).epsilon(1.e-12));
  }

  free(x);
  free(y);
  free(test);
}


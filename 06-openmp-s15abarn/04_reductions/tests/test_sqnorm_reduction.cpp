#include "vector_sqnorm.hpp"
#include "utils.hpp"

#include <iostream>

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

TEST_CASE("test vector_sqnorm_reduction"){
  const size_t n = 1e3;
  const double f1 = 0.87776;

  double *a;

  check_alloc(a, n*sizeof(double));

  fill_deterministic_parallel(a, n, f1);

  const double test = vector_sqnorm_reduction(a, n);
  
  double check = 0.0;
  for(size_t i = 0; i < n; ++i){
    check += a[i]*a[i];
  }

  std::cout << test << " " << check << '\n';

  CHECK(test == doctest::Approx(check).epsilon(n*1.e-16));

  free(a);
}


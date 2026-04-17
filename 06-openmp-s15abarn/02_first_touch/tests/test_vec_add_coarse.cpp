#include "vec_add.hpp"
#include "utils.hpp"

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

TEST_CASE("test float vec_add_coarse"){
  size_t n = 1e6;
  float *a, *b, *c;

  check_alloc(a, sizeof(float)*n);
  check_alloc(b, sizeof(float)*n);
  check_alloc(c, sizeof(float)*n);

  a[111] = 0.246;
  b[111] = 0.123;
  
  a[9999] = 0.8882;
  b[9999] = 0.1122;

  a[27881] = 0.7676;
  b[27881] = 0.4599;
  
  a[58121] = 0.8561;
  b[58121] = 0.7091;

  a[73675] = 0.3808;
  b[73675] = 0.3119;

  a[96334] = 0.9636;
  b[96334] = 0.4729;

#pragma omp parallel
  {
    vec_add_f_coarse(c,a,b,n);
  }

  CHECK(c[111] == doctest::Approx(0.246 + 0.123).epsilon(1.e-6));
  CHECK(c[9999] == doctest::Approx(0.8882 + 0.1122).epsilon(1.e-6));
  CHECK(c[27881] == doctest::Approx(0.7676 + 0.4599).epsilon(1.e-6));
  CHECK(c[58121] == doctest::Approx(0.8561 + 0.7091).epsilon(1.e-6));
  CHECK(c[73675] == doctest::Approx(0.3808 + 0.3119).epsilon(1.e-6));
  CHECK(c[96334] == doctest::Approx(0.9636 + 0.4729).epsilon(1.e-6));

  free(a);
  free(b);
  free(c);
}

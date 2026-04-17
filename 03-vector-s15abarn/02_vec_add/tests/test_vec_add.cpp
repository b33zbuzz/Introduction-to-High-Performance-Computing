#include "vec_add.hpp"
#include "utils.hpp"

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

TEST_CASE("test float vec_add"){
  size_t n = 1e7;
  float *a, *b, *c;

  check_alloc(a, sizeof(float)*n);
  check_alloc(b, sizeof(float)*n);
  check_alloc(c, sizeof(float)*n);

  a[111] = 0.246;
  b[111] = 0.123;

  vec_add_f(c,a,b,n);
  CHECK(c[111] == doctest::Approx(0.246 + 0.123).epsilon(1.e-6));

  free(a);
  free(b);
  free(c);
}

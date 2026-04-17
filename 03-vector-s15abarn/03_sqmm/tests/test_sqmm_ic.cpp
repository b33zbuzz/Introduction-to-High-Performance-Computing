#include "matrix.hpp"
#include "mm.hpp"
#include "utils.hpp"

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

TEST_CASE("test float matrix multiply with loop interchange"){
  size_t n = 1e2;

  Matrix<float> A(n), B(n), C(n);

  A.fill_deterministic();
  B.fill_deterministic();

  sqmm_ic(C,A,B);
  printf("ic C(3,7): %.6f\n", C(3,7));
  CHECK(C(3,7) == doctest::Approx(292.501656).epsilon(1.e-6));
}


#include <cstddef>

using std::size_t;

void vec_add_f(float * const c, float const * const a, float const * const b, const size_t n)
{
  #pragma omp parallel for
  for(size_t i = 0; i < n; ++i)
  {
    c[i] = a[i] + b[i];
  }
}

void vec_add_f_coarse(float * const c, float const * const a, float const * const b, const size_t n)
{
  #pragma omp for
  for(size_t i = 0; i < n; ++i)
  {
    c[i] = a[i] + b[i];
  }
}


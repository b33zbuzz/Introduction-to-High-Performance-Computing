#include <cstddef>

using std::size_t;

void vec_add_f(float * const c, float const * const a, float const * const b, const size_t n)
{
  // TODO: implement vector addition
  for(size_t i = 0; i < n; i++)
  {
    c[i] = a[i] + b[i];
  }
}

void vec_add_d(double * const c, double const * const a, double const * const b, const size_t n)
{
  // TODO: implement vector addition
  for(size_t i = 0; i < n; i++)
  {
    c[i] = a[i] + b[i];
  }
}

#include <cstddef>

template <typename T>
void copy(T * const c, const T * const a, const size_t n) noexcept
{
  #pragma omp for
  for(size_t i = 0; i < n; ++i){
    c[i] = a[i];
  }
}

template <typename T>
void scale(T * const c, const T * const a, const T alpha, const size_t n) noexcept
{
  #pragma omp for
  for(size_t i = 0; i < n; ++i){
    c[i] = alpha*a[i];
  }
}

template <typename T>
void add(T * const c, const T * const a, const T * const b, const size_t n) noexcept
{
  #pragma omp for
  for(size_t i = 0; i < n; ++i){
    c[i] = a[i] + b[i];
  }
}

template <typename T>
void triad(T * const c, const T * const a, const T * const b, const T alpha, const size_t n) noexcept
{
  #pragma omp for
  for(size_t i = 0; i < n; ++i){
    c[i] = a[i] + alpha*b[i];
  }
}

template void copy<double>(double * const, const double * const, const size_t);
template void scale<double>(double * const, const double * const, const double, const size_t);
template void add<double>(double * const, const double * const, const double * const, const size_t);
template void triad<double>(double * const, const double * const, const double * const, const double, const size_t);

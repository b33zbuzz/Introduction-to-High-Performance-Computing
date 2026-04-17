#include <cstddef>
#include "matrix.hpp"

template <typename T>
void matvec_naive(T * const y, const Matrix<T> & A, const T * const x)
{
  const size_t n = A.get_n();
  for(size_t i = 0; i < n; ++i)
  {
    y[i] = 0;
    for(size_t j = 0; j < n; ++j)
    {
      y[i] += A(i,j) * x[j];
    }
  }
}

template <typename T>
void matvec_tmp(T * const y, const Matrix<T> & A, const T * const x)
{
  const size_t n = A.get_n();
  for(size_t i = 0; i < n; ++i)
  {
    T tmp = 0.0;
    for(size_t j = 0; j < n; ++j)
    {
      tmp += A(i,j) * x[j];
    }
    y[i] = tmp;
  }
}

template void matvec_naive<double>(double * const y, const Matrix<double> & A, const double * const x);
template void matvec_tmp<double>(double * const y, const Matrix<double> & A, const double * const x);

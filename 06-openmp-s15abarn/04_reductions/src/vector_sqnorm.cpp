#include <cstddef>

template <typename T>
T vector_sqnorm_critical(const T * const x, const size_t n)
{
  T sum = 0.0;
#pragma omp parallel for
  for(size_t i = 0; i < n; ++i)
  {
      #pragma omp critical
      sum += x[i]*x[i]; 
  }
  return sum;
}

template <typename T>
T vector_sqnorm_atomic(const T * const x, const size_t n)
{
  T sum = 0.0;
#pragma omp parallel for
  for(size_t i = 0; i < n; ++i)
  {
    #pragma omp atomic
    sum += x[i]*x[i]; 
  }
  return sum;
}

template <typename T>
T vector_sqnorm_reduction(const T * const x, const size_t n)
{
  T sum = 0.0;
#pragma omp parallel for reduction(+:sum)
  for(size_t i = 0; i < n; ++i)
  {
    sum += x[i]*x[i]; 
  }
  return sum;
}

template double vector_sqnorm_critical<double>(const double * const x, const size_t n);
template double vector_sqnorm_atomic<double>(const double * const x, const size_t n);
template double vector_sqnorm_reduction<double>(const double * const x, const size_t n);

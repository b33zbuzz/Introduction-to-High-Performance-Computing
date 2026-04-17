#pragma once 

#include <cstdlib>
#include <cstdio>
#include <cmath>

template<typename T>
void check_alloc(T* & x, const size_t bytes, const size_t alignment = 32)
{
  void* ptr = std::aligned_alloc(alignment, bytes);
  if(ptr == NULL){
    printf("Allocation of %lu bytes failed.\n", bytes);
    exit(EXIT_FAILURE);
  }
  x = static_cast<T*>(ptr);
}

  template <typename T>
void fill_deterministic(T* x, const size_t n, const T factor = 1.0)
{
  for(size_t i = 0; i < n; ++i)
  {
    x[i] = factor * T(i+1);
  }
}

template <typename T>
void fill_deterministic_parallel(T* x, const size_t n, const T factor = 1.0)
{
  #pragma omp parallel for
  for(size_t i = 0; i < n; ++i)
  {
    x[i] = factor * T(i+1);
  }
}


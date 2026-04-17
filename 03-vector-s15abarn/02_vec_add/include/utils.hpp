#pragma once 

#include <cstdlib>
#include <cstdio>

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
void fill_deterministic(T* x, const size_t N)
{
  for(size_t i = 0; i < N; ++i){
    x[i] = T(i * 0.123);
  }
}

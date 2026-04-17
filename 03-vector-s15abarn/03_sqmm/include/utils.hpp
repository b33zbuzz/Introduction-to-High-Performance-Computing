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


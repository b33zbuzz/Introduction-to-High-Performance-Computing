#pragma once

#include <string>

template <typename T>
T vector_sqnorm_critical(const T * const x, const size_t n);

template <typename T>
T vector_sqnorm_atomic(const T * const x, const size_t n);

template <typename T>
T vector_sqnorm_reduction(const T * const x, const size_t n);

typedef enum {
  SQNORM_CRITICAL,
  SQNORM_ATOMIC,
  SQNORM_REDUCTION
} sqnorm_t;

std::string sqnorm_impl_string(const sqnorm_t impl)
{
  switch(impl)
  {
    case(SQNORM_CRITICAL):
      return "critical";
      break;
    case(SQNORM_ATOMIC):
      return "atomic";
      break;
    case(SQNORM_REDUCTION):
      return "reduction";
      break;
    default:
      return "invalid";
      break;
  }
}

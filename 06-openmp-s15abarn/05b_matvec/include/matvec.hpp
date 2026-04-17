#pragma once

#include "matrix.hpp"

template <typename T>
void
matvec_tmp(T * const y, const Matrix<T> & A, const T * const x);

template <typename T>
void
matvec_naive(T * const y, const Matrix<T> & A, const T * const x);

typedef enum {
  MATVEC_NAIVE,
  MATVEC_TMP
} matvec_t;

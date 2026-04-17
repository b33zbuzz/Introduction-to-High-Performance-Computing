#pragma once 
#include "matrix.hpp"

template <typename T>
void sqmm(Matrix<T> & C, const Matrix<T> & A, const Matrix<T> & B) noexcept;

template <typename T>
void sqmm_ic(Matrix<T> & C, const Matrix<T> & A, const Matrix<T> & B) noexcept;


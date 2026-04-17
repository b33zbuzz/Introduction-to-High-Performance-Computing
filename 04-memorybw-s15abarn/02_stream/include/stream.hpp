#pragma once 

#include <cstddef>

template <typename T>
void copy(T * const b, const T* const a, const size_t n) noexcept;

template <typename T>
void scale(T * const b, const T* const a, const T alpha, const size_t n) noexcept;

template <typename T>
void add(T* const c, const T* const a, const T* const b, const size_t n) noexcept;

template <typename T>
void triad(T* const c, const T* const a, const T* const b, const T alpha, const size_t n) noexcept;


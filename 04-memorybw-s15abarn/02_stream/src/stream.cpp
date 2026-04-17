#include <cstddef>

template <typename T>
void copy(T * const c, const T * const a, const size_t n) noexcept
{
}

template <typename T>
void scale(T * const c, const T * const a, const T alpha, const size_t n) noexcept
{
}

template <typename T>
void add(T * const c, const T * const a, const T * const b, const size_t n) noexcept
{
}

template <typename T>
void triad(T * const c, const T * const a, const T * const b, const T alpha, const size_t n) noexcept
{
}

// explcitly specialise for "double"
template void copy<double>(double * const, const double * const, const size_t);
template void scale<double>(double * const, const double * const, const double, const size_t);
template void add<double>(double * const, const double * const, const double * const, const size_t);
template void triad<double>(double * const, const double * const, const double * const, const double, const size_t);


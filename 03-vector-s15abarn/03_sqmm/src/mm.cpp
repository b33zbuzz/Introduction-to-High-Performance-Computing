#include "matrix.hpp"

template <typename T>
void sqmm(Matrix<T> & C, const Matrix<T> & A, const Matrix<T> & B) noexcept
{
  const size_t n = C.get_n();
  // TODO: implement naive matrix multiplication
}

template <typename T>
void sqmm_ic(Matrix<T> & C, const Matrix<T> & A, const Matrix<T> & B) noexcept
{
  const size_t n = C.get_n();
  C.zero_out();

  // TODO: implement matrix multiplication with loop interchange
}

template void sqmm<float>(Matrix<float> &, const Matrix<float> &, const Matrix<float> &);
template void sqmm_ic<float>(Matrix<float> &, const Matrix<float> &, const Matrix<float> &);


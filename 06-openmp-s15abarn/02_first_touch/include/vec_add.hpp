#pragma once 

#include <cstddef>

using std::size_t;

void vec_add_f(float * const c, float const * const a, float const * const b, const size_t n);
void vec_add_f_coarse(float * const c, float const * const a, float const * const b, const size_t n);

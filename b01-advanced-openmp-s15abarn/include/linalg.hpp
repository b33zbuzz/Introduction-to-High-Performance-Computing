#pragma once

#include "lattice.hpp"

template <typename F, typename geom_t>
void add(lattice<F,geom_t> & c, const lattice<F,geom_t> &a, const lattice<F,geom_t> &b)
{
  const size_t N = c.get_size();
#pragma omp parallel for
  for(size_t idx = 0; idx < N; ++idx)
  {
    c(idx) = a(idx) + b(idx);
  }
}

template <typename F, typename geom_t>
void sub(lattice<F,geom_t> & c, const lattice<F,geom_t> &a, const lattice<F,geom_t> &b)
{
  const size_t N = c.get_size();
#pragma omp parallel for
  for(size_t idx = 0; idx < N; ++idx)
  {
    c(idx) = a(idx) - b(idx);
  }
}

template <typename F, typename geom_t>
void axpy(lattice<F,geom_t> & y, const lattice<F,geom_t> & x, const F alpha)
{
  const size_t N = y.get_size();
#pragma omp parallel for
  for(size_t idx = 0; idx < N; ++idx)
  {
    y(idx) += alpha*x(idx);
  }
}

template <typename F, typename geom_t>
void xpay(lattice<F,geom_t> &y, const lattice<F,geom_t> & x, const F alpha)
{
  const size_t N = y.get_size();
#pragma omp parallel for
  for(size_t idx  = 0; idx < N; ++idx)
  {
    y(idx) = x(idx) + alpha*y(idx);
  }
}

template <typename F, typename geom_t>
F inner_prod(const lattice<F,geom_t> & x1, const lattice<F,geom_t> & x2)
{
  const size_t N = x1.get_size();
  F prod = 0.0;
#pragma omp parallel for reduction(+:prod)
  for(size_t idx = 0; idx < N; ++idx) 
  {
    prod += x1(idx) * x2(idx); 
  }
  return prod;
}

template <typename F, typename geom_t>
F sqnorm(const lattice<F,geom_t> & x)
{
  const size_t N = x.get_size();
  F prod = 0.0;
#pragma omp parallel for reduction(+:prod)
  for(size_t idx = 0; idx < N; ++idx)
  {
    prod += x(idx)*x(idx);
  }
  return prod;
}

template <typename F, typename geom_t>
F max(const lattice<F,geom_t> & x)
{
  const size_t N = x.get_size();
  F max_x = 0.0;
#pragma omp parallel for reduction(max:max_x)
  for(size_t idx = 0; idx < N; ++idx)
  {
    if(max_x < x(idx))
    {
      max_x = x(idx);
    }
  }
  return max_x;
}


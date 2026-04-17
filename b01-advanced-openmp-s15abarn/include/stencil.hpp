#pragma once

#include "lattice.hpp"

#include <array>
#include <complex>

// the Laplacian with periodic boundary conditions
// is singular so we need to add a small "mass term"
#define FOUR_PLUS_EPS 4.000001

template <typename F, typename geom_t>
__attribute__((always_inline))
inline
void
stencil_2d_pull(lattice<F,geom_t> & out, 
                lattice<F,geom_t> const & in,
                const std::size_t out_idx)
{
  assert( &out != &in );
  out(out_idx) = -static_cast<F>(FOUR_PLUS_EPS)*in(out_idx) +
                   in.left(out_idx) +
                   in.right(out_idx) +
                   in.up(out_idx) +
                   in.down(out_idx);
}  

template <typename F, typename geom_t>
__attribute__((always_inline))
inline
void
stencil_2d_push(lattice<F,geom_t> & out, 
                lattice<F,geom_t> const & in,
                const std::size_t in_idx)
{
  assert( &out != &in );
  #pragma omp atomic
  out.rw_right(in_idx) += in(in_idx);
  #pragma omp atomic
  out.rw_left(in_idx)  += in(in_idx);
  #pragma omp atomic
  out.rw_down(in_idx)  += in(in_idx);
  #pragma omp atomic
  out.rw_up(in_idx)    += in(in_idx);
}

template <typename F, typename geom_t>
__attribute__((always_inline))
inline
void
stencil_2d_halo(lattice<F,geom_t> & out, 
                std::array<lattice<F,geom_t>,4> & halo, 
                lattice<F,geom_t> const & in, 
                const std::size_t in_idx)
{
  assert( &out != &in );
  out(in_idx)                 = -static_cast<F>(FOUR_PLUS_EPS)*in(in_idx); 
  halo[LEFT].rw_right(in_idx) = in(in_idx);
  halo[RIGHT].rw_left(in_idx) = in(in_idx);
  halo[UP].rw_down(in_idx)    = in(in_idx);
  halo[DOWN].rw_up(in_idx)    = in(in_idx);
}

template <typename F, typename geom_t>
__attribute__((always_inline))
inline
void
stencil_2d_halo_accum(lattice<F,geom_t> & out, 
                      std::array<lattice<F,geom_t>,4> const & halo, 
                      const std::size_t idx)
{
    #pragma omp atomic
    out(idx) += halo[LEFT](idx) + 
                halo[RIGHT](idx) + 
                halo[UP](idx) + 
                halo[DOWN](idx);
}

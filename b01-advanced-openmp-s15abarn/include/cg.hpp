#pragma once

#include "geometry.hpp"
#include "lattice.hpp"
#include "linalg.hpp" 
#include "stencil.hpp"

template <typename F, typename geom_t>
void A(lattice<F,geom_t> & out, const lattice<F,geom_t> & in)
{
  const size_t N = out.get_size();
  #pragma omp parallel for
  for(size_t idx = 0; idx < N; ++idx)
  {
    stencil_2d_pull(out,in,idx);
  }
}

struct cg_out_t
{
  size_t n_iter;
  double reached_tol;
};

template<typename F, typename geom_t>
cg_out_t
cg(lattice<F,geom_t> & x, const lattice<F,geom_t> & b, const geom_t & geom,
   const double tol, const size_t max_iter, const bool verbose)
{
  using lat_t = lattice<F,geom_t>;

  lat_t p(geom);
  lat_t r(geom);
  lat_t Ap(geom);

  F rnorm = 0.0;
  F rold = 0.0;
  F alpha = 0.0;
  F beta = 0.0;

  r = b;
  p = r;
  rold = sqnorm(r);
  if(verbose) printf("[CG] iter: 0, res: %.6e\n", sqrt(rold));
  for(size_t i = 1; i <= max_iter; ++i){
    A(Ap, p);
    alpha = rold / inner_prod(p, Ap);

    // Update solution and residual
    axpy(x, p, alpha);
    axpy(r, Ap, -alpha);

    // Calculate new residual norm
    rnorm = sqnorm(r);

    if(verbose) printf("[CG]  iter: %lu, res: %.6e\n", i, sqrt(rnorm));
    if( sqrt(rnorm) <= tol ){
      return cg_out_t{i, sqrt(rnorm)};
    }
    
    // Update p for next iteration
    beta = rnorm / rold;
    xpay(p, r, beta);

    rold = rnorm;
  }
  return cg_out_t{max_iter, sqrt(rnorm)};
}


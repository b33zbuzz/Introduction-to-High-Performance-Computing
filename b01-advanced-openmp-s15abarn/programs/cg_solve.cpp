#include "lattice.hpp"
#include "geometry.hpp"
#include "cg.hpp"
#include "stopwatch.hpp"

#include "cmdargs.hpp"

#include <cstdlib>
#include <cstdio>
#include <omp.h>

using geom_t = geometry<BCS_PERIODIC,true>;
using lat_t = lattice<double,geom_t>;

int main(int argc, char ** argv)
{
  cmdargs args(&argc,&argv,"cg_solve");
  if( args.parse_rval != 0 ){
    exit(1);
  }

  const size_t Ns = args.size;
  geom_t geom(Ns,Ns);

  lat_t x(geom);
  lat_t b(geom);

  b.fill_deterministic();

  const size_t max_iter = args.max_iter;
  // we use a relative tolerance tol / sqrq(||b||) = 1.e-8;
  const double tol = sqrt(sqnorm(b))*1.e-8;

  Stopwatch timer;
  timer.start();
  const cg_out_t cg_out = cg(x,b,geom,tol,max_iter,true);
  timer.stop();
  const double elapsed = timer.elapsed();

  if( cg_out.n_iter <= max_iter && cg_out.reached_tol <= tol )
  {
    printf("CG converged in %lu iterations, time to solution %.3e sec.\nIterated residual norm: %.6e\n", 
           cg_out.n_iter, elapsed, cg_out.reached_tol);
  } else {
    printf("CG did not converge in %lu iterations in %.3e sec.\nIterated residual norm: %.6e\n", 
           max_iter, elapsed, cg_out.reached_tol);
  }

  // compute true residual r_true = Ax-b
  lat_t Ax(geom);
  lat_t Ax_mb(geom);
  A(Ax,x);
  sub(Ax_mb,Ax,b);

  double true_res = sqrt(sqnorm(Ax_mb));

  printf("True residual norm:     %.6e\n", true_res);
  if( true_res > 2*tol ){
    printf("True residual more than a factor of 2 larger than target: %.6e > 2 * %.6e\n",
           true_res, tol);
    exit(1);
  }

  return 0;
}

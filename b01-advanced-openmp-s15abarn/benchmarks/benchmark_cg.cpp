#include "lattice.hpp"
#include "geometry.hpp"
#include "cg.hpp"
#include "stopwatch.hpp"

#include "cmdargs.hpp"

#include <cstdlib>
#include <cstdio>
#include <omp.h>


template <bool dynidcs>
void
run_benchmark(const size_t Ns)
{
  using geom_t = geometry<BCS_PERIODIC,dynidcs>;
  using lat_t = lattice<double,geom_t>;

  geom_t geom(Ns,Ns);

  lat_t x(geom);
  lat_t b(geom);

  // we use an RHS which is basically impossible to solve
  // as we want as many iterations as possible to run through
  b.fill_deterministic(true);

  const size_t test_iter = 5 + 16384 / x.get_size();
  // since this is supposed to benchmark we are going to use an impossible
  // tolerance as we want as many iterations as possible to run through
  const double tol = 0;

  Stopwatch timer;
  timer.start();
  const cg_out_t cg_test = cg(x,b,geom,tol,test_iter,false);
  timer.stop();
  const double t_test = timer.elapsed() / cg_test.n_iter;

  const size_t n_max_iter = 3 + size_t(1.0 / t_test);

  x.zero_out();
  timer.start();
  const cg_out_t cg_out = cg(x,b,geom,tol,n_max_iter,false);
  timer.stop();
  const double elapsed = timer.elapsed();

  const double vec_size = double(x.get_size());
  const size_t n_iter = cg_out.n_iter;
  const double mem_per_vec = vec_size * sizeof(double);
  // we count: x,r,p,Ap but not b since we read that only once
  const double cg_mem = 4*mem_per_vec;
  // to compute something like an algorithmic bandwidth we add 
  // up all loads and stores
  const double cg_algo_mem = 18*mem_per_vec;

  const double inner_prod_flops = 2 * vec_size;
  const double axpy_flops = 2 * vec_size;
  const double xpay_flops = 2 * vec_size;
  const double stencil_flops = 5 * vec_size;

  printf("%7d %4d %6lu %10.3e %11.3e %6lu %11.3e %11.3e %11.3e %11.3e\n",
         dynidcs, omp_get_max_threads(), Ns, cg_mem/1024/1024, cg_algo_mem/1024/1024, n_iter,
         1.e-9*n_iter*cg_mem / elapsed, 
         1.0e-9*( n_iter*cg_algo_mem + mem_per_vec ) / elapsed,
         elapsed / n_iter,
         1.e-9 * ( n_iter * ( stencil_flops + 2 * inner_prod_flops + 2 * axpy_flops + xpay_flops ) +
                   inner_prod_flops ) / elapsed);
}

int main(int argc, char ** argv)
{
  cmdargs args(&argc,&argv,"benchmark_cg");
  if( args.parse_rval != 0 ){
    exit(1);
  }
  if( args.print_header ){
    printf("%7s %4s %6s %10s %11s %6s %11s %11s %11s %11s\n", 
           "dynidcs", "n_th", "size", "ws", "cg_algo_mem", "n_iter", "bw", "cg_bw", "t_iter", "perf");
  }

  run_benchmark<false>(args.size);
  run_benchmark<true>(args.size);
  
  return 0;
}

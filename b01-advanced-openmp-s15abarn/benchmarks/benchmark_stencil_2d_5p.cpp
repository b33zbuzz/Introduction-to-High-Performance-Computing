#include "geometry.hpp"
#include "stencil_benchmark.hpp"

#include "cmdargs.hpp"

#include <cstdlib>
#include <cstdio>
#include <omp.h>

using ftype = double;

int main(int argc, char ** argv)
{
  cmdargs args(&argc,&argv,"benchmark_stencil_2d_5p");
  if( args.parse_rval != 0 ){
    exit(1);
  }

  if( args.print_header ){
    print_header();
  }

  stencil_benchmark<ftype,BCS_PERIODIC,false>(args.size).run();
  stencil_benchmark<ftype,BCS_PERIODIC,true>(args.size).run();

  return 0;
}

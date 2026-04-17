#pragma once

#include "geometry.hpp"
#include "lattice.hpp"
#include "stencil.hpp"
#include "stopwatch.hpp"

#include <string>
#include <array>
#include <utility>
#include <cstdio>
#include <omp.h>

void print_header(void)
{
  printf("%9s %5s %7s %10s %12s %4s %7s %10s %10s %10s %10s\n",
         "kernel","size","dynidcs","ws",
         "stencil_mem","n_th","n_iter","t_iter",
         "bw","stencil_bw","perf");
}

void print_result(char const * const kernel, std::size_t size, bool dynidcs, std::size_t working_set,
                  std::size_t stencil_mem, std::size_t n_iter, std::size_t n_flops,
                  double seconds, std::size_t n_threads)
{ 
  printf("%9s %5lu %7d %10.3e %12.3e %4lu %7lu %10.3e %10.3e %10.3e %10.3e\n",
          kernel,
          size,
          (int)dynidcs,
          (double)working_set/1024/1024,
          (double)stencil_mem/1024/1024,
          n_threads,
          n_iter,
          seconds/n_iter, 
          1.e-9*double(n_iter)*double(working_set)/seconds, 
          1.e-9*double(n_iter)*double(stencil_mem)/seconds, 
          1.e-9*double(n_iter)*double(n_flops)/seconds);
}

// for a consistent interface we pass in the halo even though we don't need it
template <typename lat_t, typename halo_t>
void stencil_2d_pull_benchmark(const std::size_t n_iter, const std::size_t N, lat_t & lat1, lat_t & lat2, halo_t & halo)
{
  #pragma omp parallel
  {
    for(std::size_t i = 0; i < n_iter; ++i){
      // switch input and output at every iteration
      lat_t & out = n_iter % 2 == 0 ? lat1 : lat2; 
      const lat_t & in = n_iter % 2 == 0 ? lat2 : lat1;
      
      #pragma omp for 
      for(std::size_t idx = 0; idx < N; ++idx){
        stencil_2d_pull(out, in, idx);
      }
    }
  }
  // prevent a smart compiler from optimising away the loop
  if( lat2(1,1) == 0 || lat1(1,1) == 0 ){
    printf("zero\n");
  }
}

// for a consistent interface we pass in the halo even though we don't need it
template<typename lat_t, typename halo_t>
void stencil_2d_push_benchmark(const std::size_t n_iter, const std::size_t N, lat_t & lat1, lat_t & lat2, halo_t & halo)
{
  #pragma omp parallel
  {
    for(std::size_t i = 0; i < n_iter; ++i)
    {
      lat_t & out = n_iter % 2 == 0 ? lat1 : lat2; 
      const lat_t & in = n_iter % 2 == 0 ? lat2 : lat1;

      #pragma omp for
      for(std::size_t idx = 0; idx < N; ++idx){
        out(idx) = -FOUR_PLUS_EPS * in(idx);
      }
      #pragma omp for
      for(std::size_t idx = 0; idx < N; ++idx){
        stencil_2d_push(out, in, idx);
      }
    }
  }
  // prevent a smart compiler from optimising away the loop
  if( lat2(1,1) == 0 || lat1(1,1) == 0 ){
    printf("zero\n");
  }
}

template<typename lat_t, typename halo_t>
void stencil_2d_halopush_benchmark(const std::size_t n_iter, const std::size_t N, lat_t & lat1, lat_t & lat2, halo_t & halo)
{
  #pragma omp parallel
  {
    for(std::size_t i = 0; i < n_iter; ++i)
    {
      lat_t & out = n_iter % 2 == 0 ? lat1 : lat2; 
      const lat_t & in = n_iter % 2 == 0 ? lat2 : lat1;
      #pragma omp for
      for(std::size_t idx = 0; idx < N; ++idx)
      {
        stencil_2d_halo(out, halo, in, idx);
      }
      #pragma omp for
      for(std::size_t idx = 0; idx < N; ++idx)
      {
        stencil_2d_halo_accum(out, halo, idx);
      }
    }
  }  
  // prevent a smart compiler from optimising away the loop
  if( lat2(1,1) == 0 || lat1(1,1) == 0 ){
    printf("zero\n");
  }
}

template <typename ftype, boundary_t bcs, bool dynidcs>
class stencil_benchmark {
private:
  using geom_t = geometry<bcs,dynidcs>;
  using lat_t = lattice<ftype,geom_t>;
  using halo_t = std::array<lat_t,4>;

  geom_t m_geom;
  lat_t  m_lat1;
  lat_t  m_lat2;
  halo_t m_halo;

  const std::size_t m_s;
  const std::size_t m_N;

public:
  stencil_benchmark() = delete;

  stencil_benchmark(const std::size_t s) :
    m_geom(s,s),
    m_lat1(m_geom),
    m_lat2(m_geom),
    m_halo{lat_t(m_geom), lat_t(m_geom), lat_t(m_geom), lat_t(m_geom)},
    m_s(s),
    m_N(s*s) 
    {
      m_lat1.fill_deterministic();
      m_lat2.fill_deterministic();
    }
  
  void run(void)
  {
    constexpr std::size_t stencil_flops = 5; // 4 subtractions, 1 multiplication
 
    // the stencil performs 5 reads and 1 write
    constexpr std::size_t stencil_bytes = (5+1)*sizeof(ftype);
    const std::size_t stencil_mem = stencil_bytes*m_N;
  
    // if the stencil were applied with perfect cache reuse (reading
    // each individual datum only once), this would require
    // N*sizeof(ftype) input and N*sizeof(ftype) output
    // that is our working set
    const std::size_t working_set = 2*sizeof(ftype)*m_N;
  
    // run n_test test iterations to fill the caches and determine an
    // appropriate number of benchmark iterations
    const std::size_t n_test = 1 + 1024 / m_N;

    Stopwatch timer;
    decltype(timer.elapsed()) elapsed;
    
    using pair_t = decltype(std::make_pair(std::string("kernel"), stencil_2d_pull_benchmark<lat_t, halo_t>)); 
    std::array<pair_t,3> benchmarks = {std::make_pair("pull", stencil_2d_pull_benchmark<lat_t, halo_t>),
                                       std::make_pair("push", stencil_2d_push_benchmark<lat_t, halo_t>),
                                       std::make_pair("halopush", stencil_2d_halopush_benchmark<lat_t, halo_t>)};

    for( auto & benchmark : benchmarks ){
      timer.start();
      benchmark.second(n_test, m_N, m_lat1, m_lat2, m_halo);
      timer.stop();
      elapsed = timer.elapsed();
      // we want to measure for at least 0.4 seconds and need to perform at least two
      // iterations
      const size_t n_iter = 2 + 0.4 / elapsed;
      timer.start();
      benchmark.second(n_iter, m_N, m_lat1, m_lat2, m_halo);
      timer.stop();
      elapsed = timer.elapsed();
      print_result(benchmark.first.c_str(), m_s, dynidcs, working_set, 
                   stencil_mem, n_iter, m_N*stencil_flops, elapsed,
                   omp_get_max_threads());
    }
  }

};

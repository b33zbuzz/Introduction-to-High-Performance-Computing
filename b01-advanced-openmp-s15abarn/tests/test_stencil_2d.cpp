#include "stencil.hpp"
#include "geometry.hpp"
#include "lattice.hpp"

#include <array>
#include <iostream>
#include <limits>

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN    
#include "doctest.h"    


template <typename F, typename geom_t>
void check_out(const lattice<F,geom_t> & out, const lattice<F,geom_t> & in, const geom_t & geom)
{
  static constexpr const double check_prec = 10 * std::numeric_limits<F>::epsilon();

  // this is only a valid test for periodic boundary conditions
  static_assert(geom_t::get_bcs() == BCS_PERIODIC);

  CHECK(doctest::Approx(out(9,6)).epsilon(check_prec) == 
      +in(9,5) + in(9,7) + in(8,6) + in(10,6) - FOUR_PLUS_EPS*in(9,6) );
  
  CHECK(doctest::Approx(out(0,0)).epsilon(check_prec) == 
      +in(0,127) + in(0,1) + in(127,0) + in(1,0) - FOUR_PLUS_EPS*in(0,0) );

  CHECK(doctest::Approx(out(127,127)).epsilon(check_prec) == 
      +in(127,126) + in(127,0) + in(126,127) + in(0,127) - FOUR_PLUS_EPS*in(127,127) );

  CHECK(doctest::Approx(out(127,12)).epsilon(check_prec) == 
      +in(127,11) + in(127,13) + in(126,12) + in(0,12) - FOUR_PLUS_EPS*in(127,12) );
  
  CHECK(doctest::Approx(out(0,33)).epsilon(check_prec) == 
      +in(0,32) + in(0,34) + in(127,33) + in(1,33) - FOUR_PLUS_EPS*in(0,33) );
  
  CHECK(doctest::Approx(out(76,127)).epsilon(check_prec) == 
      +in(76,126) + in(76,0) + in(75,127) + in(77,127) - FOUR_PLUS_EPS*in(76,127) );
}

TEST_CASE("test_stencil_2d: push_dynidcs"){
  using geom_t = geometry<BCS_PERIODIC,true>;
  using lat_t  = lattice<double,geom_t>;

  constexpr std::size_t s = 128;
  constexpr std::size_t N = s*s;

  geom_t geom(s,s);

  lat_t in(geom); 
  lat_t out(geom);
  
  in.fill_deterministic();
  
  # pragma omp parallel for 
  for(std::size_t idx = 0; idx < N; ++idx){
    out(idx) = -FOUR_PLUS_EPS*in(idx);
  }
  # pragma omp parallel for 
  for(std::size_t idx = 0; idx < N; ++idx){
    stencil_2d_push(out, in, idx);
  }
  
  check_out(out,in,geom);
}

TEST_CASE("test_stencil_2d: push_no_dynidcs"){
  using geom_t = geometry<BCS_PERIODIC,false>;
  using lat_t  = lattice<double,geom_t>;

  constexpr std::size_t s = 128;
  constexpr std::size_t N = s*s;

  geom_t geom(s,s);

  lat_t in(geom); 
  lat_t out(geom);
  
  in.fill_deterministic();

  # pragma omp parallel for
  for(std::size_t idx = 0; idx < N; ++idx){
    out(idx) = -FOUR_PLUS_EPS*in(idx);
  }
  # pragma omp parallel for
  for(std::size_t idx = 0; idx < N; ++idx){
    stencil_2d_push(out, in, idx);
  }

  check_out(out,in,geom);
}

TEST_CASE("test_stencil_2d: pull_dynidcs"){
  using geom_t = geometry<BCS_PERIODIC,true>;
  using lat_t  = lattice<double,geom_t>;

  constexpr std::size_t s = 128;
  constexpr std::size_t N = s*s;

  geom_t geom(s,s);

  lat_t in(geom); 
  lat_t out(geom);
  
  in.fill_deterministic();

  # pragma omp parallel for 
  for(std::size_t idx = 0; idx < N; ++idx){
    stencil_2d_pull(out, in, idx);
  }

  check_out(out,in,geom);
}

TEST_CASE("test_stencil_2d: pull_no_dynidcs"){
  using geom_t = geometry<BCS_PERIODIC,false>;
  using lat_t  = lattice<double,geom_t>;

  constexpr std::size_t s = 128;
  constexpr std::size_t N = s*s;

  geom_t geom(s,s);

  lat_t in(geom); 
  lat_t out(geom);
  
  in.fill_deterministic();

  # pragma omp parallel for 
  for(std::size_t idx = 0; idx < N; ++idx){
    stencil_2d_pull(out, in, idx);
  }

  check_out(out,in,geom);
}

TEST_CASE("test_stencil_2d: pushhalo_dynidcs"){
  using geom_t = geometry<BCS_PERIODIC,true>;
  using lat_t  = lattice<double,geom_t>;
  using halo_t = std::array<lat_t,4>;

  constexpr std::size_t s = 128;
  constexpr std::size_t N = s*s;

  geom_t geom(s,s);

  lat_t in(geom); 
  lat_t out(geom);
  halo_t halo{lat_t(geom), lat_t(geom), lat_t(geom), lat_t(geom)};
  
  in.fill_deterministic();

  # pragma omp parallel for
  for(std::size_t idx = 0; idx < N; ++idx){
    stencil_2d_halo(out, halo, in, idx);
  }
  # pragma omp parallel for
  for(std::size_t idx = 0; idx < N; ++idx){
    stencil_2d_halo_accum(out, halo, idx);
  }

  check_out(out,in,geom);
}

TEST_CASE("test_stencil_2d: pushhalo_no_dynidcs"){
  using geom_t = geometry<BCS_PERIODIC,false>;
  using lat_t  = lattice<double,geom_t>;
  using halo_t = std::array<lat_t,4>;

  constexpr std::size_t s = 128;
  constexpr std::size_t N = s*s;

  geom_t geom(s,s);

  lat_t in(geom); 
  lat_t out(geom);
  halo_t halo{lat_t(geom), lat_t(geom), lat_t(geom), lat_t(geom)};
  
  in.fill_deterministic();

  # pragma omp parallel for 
  for(std::size_t idx = 0; idx < N; ++idx){
    stencil_2d_halo(out, halo, in, idx);
  }
  # pragma omp parallel for
  for(std::size_t idx = 0; idx < N; ++idx){
    stencil_2d_halo_accum(out, halo, idx);
  }

  check_out(out,in,geom);
}


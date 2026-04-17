#pragma once

#include "utils.hpp"

#include <array>

typedef enum boundary_t {
  BCS_DIRICHLET,
  BCS_PERIODIC
} boundary_t;

typedef enum direction_t
{
  LEFT = 0,
  RIGHT,
  UP,
  DOWN
} direction_t;

template <boundary_t bcs, bool dynidcs = true>
class geometry { 

private:
  const std::size_t m_x_size;
  const std::size_t m_x_size_plus_halo;
  const std::size_t m_y_size;
  const std::size_t m_y_size_plus_halo;
  const std::size_t m_size; 
  const std::size_t m_size_plus_halo; 
  std::array<size_t*,4> nb_idcs;

public:
  geometry() = delete;
 
  // with Dirichlet (fixed) boundary conditions our lattice is surrounded by
  // a halo one lattice site deep which we need to account for
  // when accessing lattice sites and their neighbours
  geometry(const std::size_t x_size, const std::size_t y_size) :
    m_x_size(x_size),
    m_x_size_plus_halo( bcs == BCS_PERIODIC ? x_size : x_size + 2 ),
    m_y_size(y_size),
    m_y_size_plus_halo( bcs == BCS_PERIODIC ? x_size : y_size + 2 ),
    m_size( x_size*y_size ),
    m_size_plus_halo( m_x_size_plus_halo*m_y_size_plus_halo )
  {
    check_alloc(nb_idcs[0], sizeof(std::size_t)*m_size);
    check_alloc(nb_idcs[1], sizeof(std::size_t)*m_size);
    check_alloc(nb_idcs[2], sizeof(std::size_t)*m_size);
    check_alloc(nb_idcs[3], sizeof(std::size_t)*m_size);

    // parallel first-touch initialisation of the nehgbour indices
    #pragma omp parallel for
    for(std::size_t idx = 0; idx < m_size; ++idx)
    {
      const std::size_t y = idx / m_x_size;
      const std::size_t x = idx % m_x_size;

      if constexpr (bcs == BCS_PERIODIC){
        // with periodic boundary conditions our look-up tables
        // loop around the respective dimension
        nb_idcs[LEFT][idx]  = y*m_x_size + (x + m_x_size - 1) % m_x_size;
        nb_idcs[RIGHT][idx] = y*m_x_size + (x + 1) % m_x_size;
        nb_idcs[UP][idx]    = ( (y + 1) % m_y_size )*m_x_size + x;
        nb_idcs[DOWN][idx]  = ( (y + m_y_size - 1) % m_y_size )*m_x_size + x;
      } else {
        // with Dirichlet (fixed) boundary conditions our look-up tables point into the fixed
        // beyond the boundaries of the interior domain
        nb_idcs[LEFT][idx]  = (y + 1)*m_x_size_plus_halo + (x+1) - 1;
        nb_idcs[RIGHT][idx] = (y + 1)*m_x_size_plus_halo + (x+1) + 1;
        nb_idcs[UP][idx]    = ( (y + 1) + 1 )*m_x_size_plus_halo + (x+1);
        nb_idcs[DOWN][idx]  = ( (y + 1) - 1 )*m_x_size_plus_halo + (x+1);
      }
    }
  }
  
  [[nodiscard]]
  std::size_t get_x_size(void) const noexcept
  {
    return m_x_size;
  }

  [[nodiscard]]
  std::size_t get_y_size(void) const noexcept
  {
    return m_y_size;
  }

  [[nodiscard]]    
  __attribute__((always_inline))     
  std::size_t get_idx(const std::size_t x, const std::size_t y) const noexcept
  {
    if constexpr (bcs == BCS_PERIODIC){
      return y*m_x_size + x;
    } else {
      return (y+1) * m_x_size_plus_halo + (x+1);
    }
  }    

  [[nodiscard]]
  __attribute__((always_inline)) 
  inline
  std::size_t left(const std::size_t idx) const noexcept
  {
    if constexpr (dynidcs) {
      const std::size_t y = idx / m_x_size;
      const std::size_t x = idx % m_x_size;
      if constexpr (bcs == BCS_PERIODIC){
        // on AMD ZEN2 with GCC 13 it seems that modulo is a massive performance-killer
        //return y*m_x_size + (x + m_x_size - 1) % m_x_size;
        // so we do a ternary instead
        return y*m_x_size + ( x == 0 ? m_x_size - 1 : x - 1 );
      } else {
        // (x+1) - 1;
        return (y+1)*m_x_size_plus_halo + x;
      }
    } else {
      return nb_idcs[LEFT][idx];
    }
  }

  [[nodiscard]]
  __attribute__((always_inline))
  inline
  std::size_t right(const std::size_t idx) const noexcept
  {
    if constexpr (dynidcs) {
      const std::size_t y = idx / m_x_size;
      const std::size_t x = idx % m_x_size;
      if constexpr (bcs == BCS_PERIODIC){
        // on AMD ZEN2 with GCC 13 it seems that modulo is a massive performance-killer
        //return y*m_x_size + ((x + 1) % m_x_size);
        // so we do a ternary instead
        return y*m_x_size + ( x == m_x_size - 1 ? 0 : x+1 );
      } else {
        // (x+1)+1
        return (y+1)*m_x_size_plus_halo + x+2;
      }
    } else {
      return nb_idcs[RIGHT][idx];
    }
  }

  [[nodiscard]]
  __attribute__((always_inline))
  inline
  std::size_t up(const std::size_t idx) const noexcept
  {
    if constexpr (dynidcs) {
      const std::size_t y = idx / m_x_size;
      const std::size_t x = idx % m_x_size;
      if constexpr (bcs == BCS_PERIODIC){
        // on AMD ZEN2 with GCC 13 it seems that modulo is a massive performance-killer
        //return ( (y+1) % m_y_size )*m_x_size + x;
        // so we do a ternary instead
        return ( y == m_y_size - 1 ? 0 : y+1 )*m_x_size + x;
      } else {
        // (y+1)+1
        return (y+2)*m_x_size_plus_halo + (x+1);
      }
    } else {
      return nb_idcs[UP][idx];
    }
  }

  [[nodiscard]]
  __attribute__((always_inline))
  inline
  std::size_t down(const std::size_t idx) const noexcept
  {
    if constexpr (dynidcs) {
      const std::size_t y = idx / m_x_size;
      const std::size_t x = idx % m_x_size;
      if constexpr (bcs == BCS_PERIODIC){
        // on AMD ZEN2 with GCC 13 it seems that modulo is a massive performance-killer
        //return ( (y + m_y_size - 1) % m_y_size )*m_x_size + x;
        // so we do a ternary instead
        return ( y == 0 ? m_y_size - 1 : y-1 )*m_x_size + x;
      } else {
        // (y+1)-1
        return y*m_x_size_plus_halo + (x+1);
      }
    } else {
      return nb_idcs[DOWN][idx];
    }
  }

  [[nodiscard]]
  const auto& get_nb_idcs(void) const noexcept
  {
    return nb_idcs;
  }

  [[nodiscard]]
  boundary_t static constexpr get_bcs(void) noexcept
  {
    return bcs;
  }

};


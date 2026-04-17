#pragma once

#include "geometry.hpp"
#include "utils.hpp"

#include <cassert>
#include <cmath>
#include <memory>
#include <exception>
#include <cstring>
#include <cstdlib>

template <typename F, typename geom_t>
class lattice {
  private:
    const geom_t& m_geom;
    const std::size_t m_x_size;
    const std::size_t m_y_size;
    const std::size_t m_size;
    F* m_data;

  public:
    lattice() = delete;
     
    lattice(const geom_t& geom) :
      m_geom(geom),
      m_x_size(geom.get_x_size()),
      m_y_size(geom.get_y_size()),
      m_size(geom.get_x_size()*geom.get_y_size())
    {
      check_alloc(m_data, m_size*sizeof(F)); 
      zero_out();
    }

    void
    fill_deterministic(bool impossible = false) noexcept
    {
      // no need to assert, lattice cannot be constructed empty
#pragma omp parallel for collapse(2)
      for(std::size_t y = 0; y < m_y_size; ++y){
        for(std::size_t x = 0; x < m_x_size; ++x){
          m_data[m_geom.get_idx(x,y)] = cos(2*M_PI*static_cast<double>(x)/m_x_size) * 
                                        cos(4*M_PI*static_cast<double>(x)/m_x_size) * 
                                        sin(2*M_PI*static_cast<double>(y)/m_y_size) *
                                        sin(4*M_PI*static_cast<double>(y)/m_y_size);
          // for the benchmark we want to ensure that the solver does not converge
          // well so we can run it for many iterations
          if(impossible)
          {
            m_data[m_geom.get_idx(x,y)] += cos(-0.25*M_PI + 6*M_PI*static_cast<double>(x)/m_x_size) * 
                                           cos(8*M_PI*static_cast<double>(x)/m_x_size) * 
                                           sin(6*M_PI*static_cast<double>(y)/m_y_size) *
                                           sin(+0.5*M_PI + 8*M_PI*static_cast<double>(y)/m_y_size);
          }
        }
      }
    }
    
    [[nodiscard]]
    __attribute__((always_inline))
    inline
    F & operator()(const std::size_t idx) noexcept
    {
      assert(idx < m_x_size * m_y_size);
      return m_data[idx];
    }

    [[nodiscard]]
    __attribute__((always_inline))
    inline
    F & operator()(const std::size_t x, const std::size_t y) noexcept
    {
      assert(x < m_x_size);
      assert(y < m_y_size);
      return m_data[m_geom.get_idx(x,y)];
    }


    __attribute__((always_inline))
    inline
    void assign(const std::size_t idx, F value) noexcept
    {
      assert(idx < m_x_size * m_y_size);
      m_data[idx] = value;
    }


    [[nodiscard]]
    __attribute__((always_inline))
    inline
    F const & operator()(const std::size_t idx) const noexcept
    {
      assert(idx < m_x_size * m_y_size);
      return m_data[idx];
    }
    
    [[nodiscard]]
    __attribute__((always_inline))
    inline
    F const & operator()(const std::size_t x, const std::size_t y) const noexcept
    {
      assert(x < m_x_size);
      assert(y < m_y_size);
      return m_data[m_geom.get_idx(x,y)];
    }

    lattice &
    operator=(const lattice & rhs)
    {
#pragma omp parallel for
      for(std::size_t idx = 0; idx < m_size; ++idx)
      {
        m_data[idx] = rhs(idx);
      }
      return *this;
    }

    [[nodiscard]]
    __attribute__((always_inline))
    inline
    F const & left(const std::size_t idx) const noexcept
    {
      assert(idx < m_x_size * m_y_size);
      return m_data[m_geom.left(idx)];
    }
    
    [[nodiscard]]
    __attribute__((always_inline))
    inline
    F const & right(const std::size_t idx) const noexcept
    {
      assert(idx < m_x_size * m_y_size);
      return m_data[m_geom.right(idx)];  
    }

    [[nodiscard]]
    __attribute__((always_inline))
    inline
    F const & up(const std::size_t idx) const noexcept
    {
      assert(idx < m_x_size * m_y_size);
      return m_data[m_geom.up(idx)];
    }

    [[nodiscard]]
    __attribute__((always_inline))
    inline
    F const & down(const std::size_t idx) const noexcept
    {
      assert(idx < m_x_size * m_y_size);
      return m_data[m_geom.down(idx)];
    }
    
    [[nodiscard]]
    __attribute__((always_inline))
    inline
    F & rw_left(const std::size_t idx) const noexcept
    {
      assert(idx < m_x_size * m_y_size);
      return m_data[m_geom.left(idx)];
    }
    
    [[nodiscard]]
    __attribute__((always_inline))
    inline
    F & rw_right(const std::size_t idx) const noexcept
    {
      assert(idx < m_x_size * m_y_size);
      return m_data[m_geom.right(idx)];
    }

    [[nodiscard]]
    __attribute__((always_inline))
    inline
    F & rw_up(const std::size_t idx) const noexcept
    {
      assert(idx < m_x_size * m_y_size);
      return m_data[m_geom.up(idx)];
    }

    [[nodiscard]]
    __attribute__((always_inline))
    inline
    F & rw_down(const std::size_t idx) const noexcept
    {
      assert(idx < m_x_size * m_y_size);
      return m_data[m_geom.down(idx)];
    }

    size_t
    get_size() const noexcept
    {
      return m_size;
    }


    inline
    void zero_out(void) noexcept
    {
      // no need to assert, lattice cannot be constructed when the memory allocation fails

      // we attempt to perform first-touch allocation as locally as
      // possible
#pragma omp parallel for
      for(std::size_t idx = 0; idx < m_size; ++idx)
      {
        m_data[idx] = 0.0;

        // if we have Dirichlet boundary conditions, let's also first-touch
        // the halo sites
        if (m_geom.get_bcs() != BCS_PERIODIC) {
          const size_t y = idx / m_x_size;
          const size_t x = idx % m_x_size;
          if( x == 0 ){
            rw_left(idx) = 0.0;
          } else if (x == m_x_size - 1 ) {
            rw_right(idx) = 0.0;
          }
          if( y == 0 ){
            rw_down(idx) = 0.0;
          } else if (y == m_y_size-1){
            rw_up(idx) = 0.0;
          }
        }
    }
  }
};

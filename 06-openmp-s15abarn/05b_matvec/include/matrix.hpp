#pragma once 

#include <utils.hpp>
#include <cstring>

template <typename T>
class Matrix {
  public:
  Matrix() = delete;
  ~Matrix()
  {
    free(m_data);
    free(m_mtx);
  }

  Matrix(size_t n, size_t m) noexcept
  {
    m_n = n;
    m_m = m;
    check_alloc(m_data, n*m*sizeof(T));
    check_alloc(m_mtx, n*sizeof(T*));
    for(size_t i = 0; i < n; ++i){
      m_mtx[i] = &m_data[i*m];
      for(size_t j = 0; j < m; ++j){
        m_mtx[i][j] = 0.0;
      }
    }
  }

  Matrix(size_t n) noexcept 
    : Matrix(n,n) {};

  inline T& operator()(size_t i, size_t j) noexcept
  {
    return m_mtx[i][j];
  }
  
  inline const T& operator()(size_t i, size_t j) const noexcept
  {
    return m_mtx[i][j];
  }

  void fill_deterministic_parallel() noexcept
  {
    for(size_t i = 0; i < m_n; ++i){
      for(size_t j = 0; j < m_m; ++j){
        m_mtx[i][j] = 0.0049 * (i+1) * (j+1) + 0.0023 * (j+1);
      }
    }
  }

  void zero_out() noexcept
  {
    memset(m_data, 0, m_n*m_m*sizeof(T));
  } 

  bool is_square() const noexcept
  {
    return m_n == m_m;
  }

  size_t get_n() const noexcept
  {
    return m_n;
  }

  size_t get_m() const noexcept
  {
    return m_m;
  }

  private:

  size_t m_n;
  size_t m_m;
  T* m_data;
  T** m_mtx;
};

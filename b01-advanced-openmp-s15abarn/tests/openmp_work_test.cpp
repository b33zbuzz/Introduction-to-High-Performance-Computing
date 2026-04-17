#include <omp.h>
#include <thread>

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN    
#include "doctest.h"    

TEST_CASE("test openmp working"){
  const char * ENV_omp_num_threads = getenv("OMP_NUM_THREADS");
  const int expected_num_threads = ENV_omp_num_threads == NULL ?
                                   std::thread::hardware_concurrency() :
                                   atoi(ENV_omp_num_threads);
#pragma omp parallel
  {
    CHECK(omp_get_num_threads() == expected_num_threads);
  }
}

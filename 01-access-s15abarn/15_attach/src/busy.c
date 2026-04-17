#include <mpi.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>

#define NELEMPERCORE 2ul<<24
#define NITER 256
#define INTERVAL 128

void loop(void)
{
  double t0, t1, t_start, t_end;
  t_start = MPI_Wtime();
  t0 = t_start;


  int n_ranks, rank;
  MPI_Comm_size(MPI_COMM_WORLD, &n_ranks);
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);

  int n_threads = 1;
#pragma omp parallel
  { 
    n_threads = omp_get_num_threads();
  }

  const size_t factor = (n_threads * n_ranks) > 128 ? n_threads / 2 : n_threads;
  const size_t n_elem = factor * (NELEMPERCORE);
  if(rank == 0){
    printf("n_ranks = %d\n", n_ranks);
    printf("n_threads = %d\n", n_threads);
    printf("n_num_procs = %d\n", omp_get_num_procs());
    printf("n_num_places = %d\n", omp_get_num_places());
    printf("n_elem = %lu\n", n_elem);
    fflush(stdout);
  }

  double * a = malloc(n_elem*sizeof(double));
  double * b = malloc(n_elem*sizeof(double));
  double * c = malloc(n_elem*sizeof(double));
  double * tmp1, * tmp2;

#pragma omp parallel
  { 
    const int thread_id = omp_get_thread_num();
    const int n_iter = (NITER);
    if(thread_id == 0 && rank == 0){
      printf("n_iter = %d\n", n_iter);
      fflush(stdout);
    }
#pragma omp for
    for(size_t n = 0; n < n_elem; ++n){
      a[n] = (double)n / n_elem;
      b[n] = (double)n / (n_elem*n_elem);
      c[n] = 0.0;
    }
    for(int i = 1; i < (n_iter+1); ++i){

#pragma omp for
      for(size_t n = 0; n < n_elem; ++n){
        c[n] = (n*1.e-7) * a[n] + b[n];
      }

#pragma omp single
      {      
        tmp1 = a;
        tmp2 = b;
        a = c;
        b = tmp1;
        c = tmp2;
      }

      if(i % (INTERVAL) == 0)
      {
        if(thread_id == 0){
          t1 = MPI_Wtime();
          if(rank == 0){
            printf("iter %d, Time per iteration: %f\n", i, (t1-t0)/INTERVAL);
            fflush(stdout);
          }
          t0 = t1;
        }
      }
    }
  }
  t_end = MPI_Wtime();
  if(rank == 0){
    printf("c[128128] = %f\n", c[128128]);
    printf("Runtime: %f seconds\n", t_end-t_start);
    fflush(stdout);
  }

  free(a);
  free(b);
  free(c);
}

int main(int argc, char ** argv)
{
  MPI_Init(&argc,&argv);
  loop();
  MPI_Finalize();
  return 0;
}

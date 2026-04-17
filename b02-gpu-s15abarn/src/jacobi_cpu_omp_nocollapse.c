// -- CPU version with OpenMP (Removed loop collapse) --

// Exercise: Copy here the code jacobi_cpu_omp.c
// and remove the "collapse(2)" clauses from the loops

// -- CPU version --

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>
#define MAX_ITER 1000      // Number of iterations

// Indexing macro for 2D arrays stored in 1D
#define IDX(i,j) ((i)*N + (j))

int main(int argc, char *argv[]) {
    unsigned long int N = 512;
    if(argc<2)
        printf("missing grid size input. Using default N=512\n");
    else N = strtoul(argv[1],NULL, 0);

    //allocate vectors
    double* phi_0 = (double*)malloc(N * N * sizeof(double));
    double* phi_1 = (double*)malloc(N * N * sizeof(double));

    //initialize vectors
    #pragma omp parallel for schedule(static)
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            phi_0[IDX(i,j)] = 0.4;
            phi_1[IDX(i,j)] = 0.5;

            // boundary condition
            if (i == 0 || j == 0 || i == N - 1 || j == N - 1)
                phi_0[IDX(i,j)] = phi_1[IDX(i,j)] = 0.5;
        }
    }

    int iter = MAX_ITER; //Number of iterations

    double start = omp_get_wtime(); //Start timer

    #pragma omp parallel firstprivate(iter)
    for (iter=0; iter<MAX_ITER; iter++) {
        #pragma omp for schedule(static)
        for (int k = 1; k < N - 1; k++) {
            for (int i = 1; i < N - 1; i++) {
                //4 flops, 1 store, 4 loads
                phi_1[IDX(k,i)] = 0.25 * (phi_0[IDX(k+1,i)] + phi_0[IDX(k-1,i)] +
                    phi_0[IDX(k,i+1)] + phi_0[IDX(k,i-1)]);
            }
        }

        #pragma omp single
        {
            // Swap pointers
            double* tmp = phi_0;
            phi_0 = phi_1;
            phi_1 = tmp;
        }
    }

    double end = omp_get_wtime();

    //Performance
    double mlups = (double)(N-2)*(double)(N-2)* (double)iter;   //Lattice size updates
    double time = end-start; //sec

    printf("%d  %10.4f\n", N, mlups/(time*1000000.0));

    free(phi_0);
    free(phi_1);

    return 0;
}


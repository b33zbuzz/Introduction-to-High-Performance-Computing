// -- GPU version with OpenMP --

// Exercise: Copy here the code jacobi_cpu_omp.c
// and adapt it to create a GPU version that 
// runs on the GPU using OpenMP target
// Note: keep the "collapse(2)" clauses in your loops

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
    else N = strtoul(argv[1], NULL, 0);

    //allocate vectors
    // Mapping to the GPU, so the pointers exist on both, but the data storage will be managed by the target data region.
    double* phi_0 = (double*)malloc(N * N * sizeof(double));
    double* phi_1 = (double*)malloc(N * N * sizeof(double));

    // Data Mapping:
    // Create a data region on the GPU. 'map(alloc: ...)' allocates space on the GPU without copying the (uninitialized) CPU data, saving bandwidth.
    #pragma omp target data map(alloc: phi_0[0:N*N], phi_1[0:N*N])
    {
        // Initialization on GPU:
        // num_teams is calculated to ensure we have enough teams to cover N*N elements.
        #pragma omp target teams distribute parallel for collapse(2) \
            thread_limit(128) num_teams((N * N + 127) / 128)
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

        for (iter = 0; iter < MAX_ITER; iter++) {
            // Compute Kernel (Offloaded):
            // Iterate from 1 to N-1, so total elements = (N-2)*(N-2).
            // Adjust num_teams specifically for this smaller working set.
            #pragma omp target teams distribute parallel for collapse(2) \
                thread_limit(128) num_teams(((N-2)*(N-2) + 127) / 128)
            for (int k = 1; k < N - 1; k++) {
                for (int i = 1; i < N - 1; i++) {
                    // 4 flops, 1 store, 4 loads
                    phi_1[IDX(k,i)] = 0.25 * (phi_0[IDX(k+1,i)] + phi_0[IDX(k-1,i)] +
                        phi_0[IDX(k,i+1)] + phi_0[IDX(k,i-1)]);
                }
            }

            // Swap pointers
            double* tmp = phi_0;
            phi_0 = phi_1;
            phi_1 = tmp;
        }

        double end = omp_get_wtime();

        //Performance
        double mlups = (double)(N-2)*(double)(N-2)* (double)iter;   //Lattice size updates
        double time = end - start; //sec

        printf("%lu  %10.4f\n", N, mlups/(time*1000000.0));

    } // End of target data region (GPU memory is freed here)

    free(phi_0);
    free(phi_1);

    return 0;
}

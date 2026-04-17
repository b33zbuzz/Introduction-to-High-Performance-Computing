// -- GPU version with CUDA --

// Create here a CUDA code
// able to run Jacobi on the GPU.

#include <stdio.h>
#include <stdlib.h>
#include <cuda_runtime.h>
#include <omp.h> // Used for timing consistency

#define MAX_ITER 1000

// Initialization Kernel
// Maps a 1D global thread index to 2D grid coordinates (i, j)
__global__ void initialize_kernel(double* phi_0, double* phi_1, int N) {
    int idx = blockIdx.x * blockDim.x + threadIdx.x;
    int num_elements = N * N;

    if (idx < num_elements) {
        int i = idx / N;
        int j = idx % N;

        phi_0[idx] = 0.4;
        phi_1[idx] = 0.5;

        // Boundary conditions: Top, Left, Bottom, Right
        if (i == 0 || j == 0 || i == N - 1 || j == N - 1) {
            phi_0[idx] = 0.5;
            phi_1[idx] = 0.5;
        }
    }
}

// Jacobi Update Kernel
// Updates only the interior points. Uses 1D thread indexing mapped to 2D (k, i) coordinates.
__global__ void jacobi_kernel(double* phi_0, double* phi_1, int N) {
    // Only iterate over the interior (N-2)*(N-2) elements
    // Map thread idx 0 to element at (1,1)
    int idx = blockIdx.x * blockDim.x + threadIdx.x;

    int interior_width = N - 2;
    int num_interior = interior_width * interior_width;

    if (idx < num_interior) {
        // Map linear index back to (row, col) relative to interior
        int row_idx = idx / interior_width;
        int col_idx = idx % interior_width;

        // Shift to actual grid coordinates (1 to N-2)
        int k = row_idx + 1;
        int i = col_idx + 1;

        int current_pos = k * N + i;

        // Stencil update using 4 neighbors
        phi_1[current_pos] = 0.25 * (phi_0[(k + 1) * N + i] +
                                     phi_0[(k - 1) * N + i] +
                                     phi_0[k * N + (i + 1)] +
                                     phi_0[k * N + (i - 1)]);
    }
}

int main(int argc, char *argv[]) {
    unsigned long int N = 512;
    if (argc < 2)
        printf("Missing grid size input. Using default N=512\n");
    else
        N = strtoul(argv[1], NULL, 0);

    size_t size_bytes = N * N * sizeof(double);

    // Allocate Memory on Device (GPU)
    double *d_phi_0, *d_phi_1;
    cudaMalloc((void**)&d_phi_0, size_bytes);
    cudaMalloc((void**)&d_phi_1, size_bytes);

    // Kernel Configuration
    // Block size fixed to 256 as per instructions
    int threadsPerBlock = 256;

    // Grid size for Initialization (covers N*N)
    int numBlocksInit = (N * N + threadsPerBlock - 1) / threadsPerBlock;

    // Grid size for Jacobi Kernel (covers interior (N-2)*(N-2))
    int interior_elements = (N - 2) * (N - 2);
    int numBlocksJacobi = (interior_elements + threadsPerBlock - 1) / threadsPerBlock;

    // Initialize Vectors on GPU
    initialize_kernel<<<numBlocksInit, threadsPerBlock>>>(d_phi_0, d_phi_1, N);

    // Synchronize to ensure initialization is done before timing
    cudaDeviceSynchronize();

    int iter;
    double start = omp_get_wtime(); // Start timer

    // Time Stepping Loop
    for (iter = 0; iter < MAX_ITER; iter++) {

        // Launch Jacobi Kernel
        jacobi_kernel<<<numBlocksJacobi, threadsPerBlock>>>(d_phi_0, d_phi_1, N);

        // Swap Pointers on Host (Zero Cost)
        // Swap the handles used for the next kernel launch
        double* tmp = d_phi_0;
        d_phi_0 = d_phi_1;
        d_phi_1 = tmp;
    }

    // Wait for GPU to finish all iterations
    cudaDeviceSynchronize();

    double end = omp_get_wtime(); // End timer

    // Cleanup
    cudaFree(d_phi_0);
    cudaFree(d_phi_1);

    // Performance Calculation
    double mlups = (double)(N - 2) * (double)(N - 2) * (double)iter;
    double time = end - start;

    
    printf("%lu  %10.4f\n", N, mlups / (time * 1000000.0));

    return 0;
}

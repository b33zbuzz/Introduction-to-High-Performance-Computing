import numpy as np
import matplotlib.pyplot as plt
import glob
import os

# --- Hardware Constants (NVIDIA A100 GPU) ---
# A100 has a large 40 MiB L2 cache. L1 is per-SM and very small.
L2_CACHE_MiB = 40
WS_L2_GPU_KiB = L2_CACHE_MiB * 1024

# --- Data File ---
# Running from 'results' folder, looking for logs in '../logs'
log_files = glob.glob('../logs/log_*_jacobi_gpu_omp.out')
data_file = sorted(log_files)[-1] if log_files else '../sample_data/jacobi_gpu_omp.out'

# --- Parse the Data ---
data_points = []
if os.path.exists(data_file):
    with open(data_file, 'r') as f:
        capture = False
        for line in f:
            line = line.strip()
            # Start capturing data after the separator line
            if '---' in line:
                capture = True
                continue
            if not capture or not line:
                continue
            
            # Split by whitespace
            parts = line.split()
            if len(parts) == 2:
                try:
                    N = int(parts[0])
                    mlups = float(parts[1])
                    # Formula: 2 grids * N*N * 8 bytes / 1024
                    working_set_kib = (2 * N * N * 8) / 1024
                    data_points.append((working_set_kib, mlups))
                except ValueError:
                    continue

# --- Plotting ---
if not data_points:
    print(f"Error: No valid data points found in {data_file}")
else:
    # Sort data by Working Set Size and convert to numpy array
    data_points = np.array(sorted(data_points, key=lambda x: x[0]))
    
    plt.rcParams.update({'font.size': 11})
    fig, ax = plt.subplots(figsize=(11, 7))
    
    # Plotting the GPU performance curve
    ax.plot(data_points[:, 0], data_points[:, 1], 'o-', 
            label='GPU (OpenMP Target)', color='#2ca02c', markersize=5, linewidth=2)

    # --- Add Cache Lines ---
    # L2 is the main performance boundary for GPUs
    ax.axvline(x=WS_L2_GPU_KiB, color='black', linestyle='--', alpha=0.7, 
               label=f'A100 L2 Cache ({L2_CACHE_MiB} MiB)')

    # --- Formatting ---
    ax.set_xscale('log')
    ax.set_yscale('log')
    ax.set_title('Jacobi 2D GPU Performance (OpenMP Offloading)', weight='bold', pad=15)
    ax.set_xlabel(r'Working Set Size [KiB] ($2 \cdot N^2 \cdot 8$ bytes)', labelpad=12)
    ax.set_ylabel('Performance [MLUP/s]', labelpad=12)
    
    ax.grid(True, which="both", ls=":", alpha=0.5)
    ax.legend(loc='upper left', shadow=True)
    
    plt.tight_layout()
    
    # Save the plot
    fig.savefig("plot_jacobi_gpu_omp.pdf")
    print("Plot successfully saved to plot_jacobi_gpu_omp.pdf")

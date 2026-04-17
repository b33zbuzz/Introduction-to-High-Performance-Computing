import numpy as np
import matplotlib.pyplot as plt
import glob
import os

# --- Hardware Constants (NVIDIA A100 GPU) ---
L2_CACHE_MiB = 40
WS_L2_GPU_KiB = L2_CACHE_MiB * 1024

# --- Helper Function to Parse Logs ---
def parse_log(file_pattern, default_file):
    """
    Finds the latest log matching the pattern and parses (WorkingSet, MLUPs).
    Returns a sorted numpy array of data points.
    """
    # Find latest log file
    log_files = glob.glob(file_pattern)
    if log_files:
        data_file = sorted(log_files)[-1]
        print(f"Reading data from: {data_file}")
    else:
        data_file = default_file
        print(f"No specific log found for pattern '{file_pattern}', checking: {data_file}")

    data_points = []
    if os.path.exists(data_file):
        with open(data_file, 'r') as f:
            capture = False
            for line in f:
                line = line.strip()
                
                # Start capturing after the separator line
                if '---' in line:
                    capture = True
                    continue
                
                if not capture or not line:
                    continue
                
                parts = line.split()
                # We need at least 2 columns (N and MLUPs)
                if len(parts) >= 2:
                    try:
                        N = int(parts[0])
                        mlups = float(parts[1])
                        
                        # Working Set: 2 grids * N^2 * 8 bytes / 1024
                        working_set_kib = (2 * N * N * 8) / 1024
                        data_points.append((working_set_kib, mlups))
                    except ValueError:
                        continue
    else:
        print(f"Warning: File {data_file} not found.")
        
    if not data_points:
        return None
        
    return np.array(sorted(data_points, key=lambda x: x[0]))

# --- Load Data ---
# 1. CUDA Data (Current Exercise 2.3)
cuda_data = parse_log('../logs/log_*_jacobi_gpu_cuda.out', '../sample_data/jacobi_gpu_cuda.out')

# 2. OpenMP Data (Previous Exercise 2.2b)
omp_data = parse_log('../logs/log_*_jacobi_gpu_omp.out', '../sample_data/jacobi_gpu_omp.out')

# --- Plotting ---
plt.rcParams.update({'font.size': 11})
fig, ax = plt.subplots(figsize=(11, 7))

# Plot CUDA Curve (Purple)
if cuda_data is not None:
    ax.plot(cuda_data[:, 0], cuda_data[:, 1], '^-', 
            label='GPU (Pure CUDA)', color='#9467bd', markersize=6, linewidth=2)

# Plot OpenMP Curve (Green)
if omp_data is not None:
    ax.plot(omp_data[:, 0], omp_data[:, 1], 'o-', 
            label='GPU (OpenMP)', color='#2ca02c', markersize=5, linewidth=2, alpha=0.8)

# --- Add Cache Lines ---
ax.axvline(x=WS_L2_GPU_KiB, color='black', linestyle='--', alpha=0.7, 
           label=f'A100 L2 Cache ({L2_CACHE_MiB} MiB)')

# --- Formatting ---
ax.set_xscale('log')
ax.set_yscale('log')
ax.set_title('Jacobi 2D GPU Performance: CUDA vs OpenMP', weight='bold', pad=15)
ax.set_xlabel(r'Working Set Size [KiB] ($2 \cdot N^2 \cdot 8$ bytes)', labelpad=12)
ax.set_ylabel('Performance [MLUP/s]', labelpad=12)

ax.grid(True, which="both", ls=":", alpha=0.5)
ax.legend(loc='upper left', shadow=True)

plt.tight_layout()

# --- Save the Plot ---
output_path = "plot_jacobi_gpu_cuda.pdf"
fig.savefig(output_path)
print(f"Plot successfully saved to {output_path}")

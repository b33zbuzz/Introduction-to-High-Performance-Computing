import numpy as np
import matplotlib.pyplot as plt
import glob
import os

# --- Hardware Constants (NVIDIA A100 GPU) ---
L2_CACHE_MiB = 40
WS_L2_GPU_KiB = L2_CACHE_MiB * 1024

# --- Path Handling ---
# Look for logs in the sibling 'logs' directory
log_files = glob.glob('../logs/log_*_jacobi_gpu_omp_nocollapse.out')

if log_files:
    data_file = sorted(log_files)[-1]
    print(f"Reading data from: {data_file}")
else:
    # Fallback if specific file not found
    data_file = '../sample_data/jacobi_gpu_omp_nocollapse.out'
    print(f"No specific log found, checking: {data_file}")

# --- Parse the Data ---
data_points = []
if os.path.exists(data_file):
    with open(data_file, 'r') as f:
        capture = False
        for line in f:
            line = line.strip()
            
            # Start capturing after the header separator
            if '---' in line:
                capture = True
                continue
            
            if not capture or not line:
                continue
            
            # Parse columns: N  MLUPs/sec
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
else:
    print(f"Error: Data file {data_file} not found.")

# --- Plotting ---
if not data_points:
    print("Error: No valid data points found to plot.")
else:
    # Sort by working set size
    data_points = np.array(sorted(data_points, key=lambda x: x[0]))

    plt.rcParams.update({'font.size': 11})
    fig, ax = plt.subplots(figsize=(11, 7))
    
    # Plot Curve (Using 'x' marker and red color to signify "No Collapse")
    ax.plot(data_points[:, 0], data_points[:, 1], 'x-', 
            label='GPU (No Collapse)', color='#d62728', markersize=6, linewidth=1.5)

    # --- Add Cache Lines ---
    ax.axvline(x=WS_L2_GPU_KiB, color='black', linestyle='--', alpha=0.7, 
               label=f'A100 L2 Cache ({L2_CACHE_MiB} MiB)')

    # --- Formatting ---
    ax.set_xscale('log')
    ax.set_yscale('log')
    ax.set_title('Jacobi 2D GPU Performance (No Collapse)', weight='bold', pad=15)
    ax.set_xlabel(r'Working Set Size [KiB] ($2 \cdot N^2 \cdot 8$ bytes)', labelpad=12)
    ax.set_ylabel('Performance [MLUP/s]', labelpad=12)
    
    ax.grid(True, which="both", ls=":", alpha=0.5)
    ax.legend(loc='upper left', shadow=True)
    
    plt.tight_layout()
    
    # Save the plot
    output_path = "results/plot_jacobi_gpu_omp_nocollapse.pdf"
    
    # Ensure directory exists if running locally
    if not os.path.exists("results"):
        os.makedirs("results", exist_ok=True)
        
    fig.savefig(output_path)
    print(f"Plot successfully saved to {output_path}")

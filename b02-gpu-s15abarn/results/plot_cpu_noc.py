import numpy as np
import matplotlib.pyplot as plt
import collections
import glob
import matplotlib.lines as mlines
import os

# --- Hardware Constants (AMD EPYC 7742) ---
WS_L1_KiB = 32      
WS_L2_KiB = 512     
WS_L3_SEG_MiB = 16  

# --- Path Handling ---
# Automatically find the latest log file for the 'no-collapse' run
log_files = glob.glob('../logs/log_*_jacobi_cpu_omp_nocollapse.out')
if log_files:
    data_file = sorted(log_files)[-1]
    print(f"Reading data from: {data_file}")
else:
    # Fallback if no specific log found (or point this to your file manually)
    data_file = '../sample_data/jacobi_cpu_omp_nocollapse.out'
    print(f"No specific log found, checking: {data_file}")

# --- Data Parsing ---
data_by_threads = collections.defaultdict(list)
current_threads = None

if os.path.exists(data_file):
    with open(data_file, 'r') as f:
        for line in f:
            line = line.strip()
            if not line: continue
            
            # Detect thread block change
            if "OMP_NUM_THREADS=" in line:
                try:
                    current_threads = int(line.split('=')[1])
                except IndexError:
                    continue
                continue
            
            # Parse data lines (N  MLUPs)
            parts = line.split()
            if len(parts) == 2 and current_threads is not None:
                try:
                    N = int(parts[0])
                    mlups = float(parts[1])
                    # Working Set = 2 grids * N^2 * 8 bytes / 1024
                    ws_kib = (2 * N * N * 8) / 1024
                    data_by_threads[current_threads].append((ws_kib, mlups))
                except ValueError:
                    continue
else:
    print(f"Error: Data file {data_file} not found.")

# --- Plotting ---
plt.rcParams.update({'font.size': 10})
fig, ax = plt.subplots(figsize=(12, 8))
colors = {64: '#1f77b4', 48: '#ff7f0e', 32: '#2ca02c', 16: '#d62728'}

thread_handles = []
agg_handles = []

for n_threads in sorted(data_by_threads.keys(), reverse=True):
    data = sorted(data_by_threads[n_threads])
    if not data: continue
    ws, perf = zip(*data)
    c = colors.get(n_threads, 'black')
    
    # 1. Plot Performance Curves
    line, = ax.plot(ws, perf, 'o-', label=f'{n_threads} Threads', color=c, markersize=4, linewidth=1.5)
    thread_handles.append(line)

    # 2. Add Vertical Aggregate L3 Lines
    # Calculation: (Threads / 4 cores per CCX) * 16 MiB L3 segment
    agg_l3_kib = (n_threads / 4.0) * WS_L3_SEG_MiB * 1024
    ax.axvline(x=agg_l3_kib, color=c, linestyle='--', alpha=0.7, linewidth=1.5)
    
    # 3. Create Legend Entry for Limit
    agg_l3_mib = (n_threads / 4.0) * WS_L3_SEG_MiB
    proxy = mlines.Line2D([], [], color=c, linestyle='--', 
                          label=f'Agg. L3 Limit: {agg_l3_mib:.0f} MiB ({n_threads}t)')
    agg_handles.append(proxy)

# Physical Cache Bound Lines (Black)
l1 = ax.axvline(x=WS_L1_KiB, color='black', linestyle=':', alpha=0.5, label=f'L1 Bound ({WS_L1_KiB} KiB)')
l2 = ax.axvline(x=WS_L2_KiB, color='black', linestyle='-.', alpha=0.5, label=f'L2 Bound ({WS_L2_KiB} KiB)')
l3 = ax.axvline(x=WS_L3_SEG_MiB * 1024, color='black', linestyle='-', alpha=0.5, label=f'L3 Segment ({WS_L3_SEG_MiB} MiB)')

# --- Combined Legend Construction ---
# Grouping: Threads first, then their matching limits, then hardware bounds
all_handles = thread_handles + agg_handles + [l1, l2, l3]
ax.legend(handles=all_handles, loc='upper left', ncol=2, frameon=True, shadow=True, fontsize='small')

# --- Formatting ---
ax.set_xscale('log')
ax.set_yscale('log')
ax.set_title('Jacobi 2D CPU Performance (No Collapse) - Scaling & Cache Analysis', weight='bold', pad=15)
# Use raw string r'' for LaTeX
ax.set_xlabel(r'Working Set Size [KiB] ($2 \cdot N^2 \cdot 8$ bytes)', labelpad=12)
ax.set_ylabel('Performance [MLUP/s]', labelpad=12)
ax.grid(True, which="both", ls=":", alpha=0.4)

plt.tight_layout()

# --- Save ---
output_path = "results/plot_jacobi_cpu_omp_nocollapse.pdf"
# Ensure results dir exists
if not os.path.exists("results"):
    os.makedirs("results")
    
fig.savefig(output_path)
print(f"Plot saved to {output_path}")

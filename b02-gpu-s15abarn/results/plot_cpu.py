import numpy as np
import matplotlib.pyplot as plt
import collections
import glob
import matplotlib.lines as mlines

# --- Hardware Constants (AMD EPYC 7742) ---
WS_L1_KiB = 32      
WS_L2_KiB = 512     
WS_L3_SEG_MiB = 16  

# --- Path Handling ---
log_files = glob.glob('../logs/log_*_jacobi_cpu_omp.out')
data_file = sorted(log_files)[-1] if log_files else '../sample_data/jacobi_cpu_omp.out'

# --- Data Parsing ---
data_by_threads = collections.defaultdict(list)
current_threads = None

with open(data_file, 'r') as f:
    for line in f:
        line = line.strip()
        if not line or "OMP_NUM_THREADS=" not in line:
            if current_threads is not None and len(line.split()) == 2:
                try:
                    parts = line.split()
                    N, mlups = int(parts[0]), float(parts[1])
                    # Working Set = 2 grids * N^2 * 8 bytes / 1024 [cite: 9, 13]
                    ws_kib = (2 * N * N * 8) / 1024
                    data_by_threads[current_threads].append((ws_kib, mlups))
                except ValueError: continue
            continue
        current_threads = int(line.split('=')[1])

# --- Plotting ---
plt.rcParams.update({'font.size': 10})
fig, ax = plt.subplots(figsize=(12, 8))
colors = {64: '#1f77b4', 48: '#ff7f0e', 32: '#2ca02c', 16: '#d62728'}

thread_handles = []
agg_handles = []

for n_threads in sorted(data_by_threads.keys(), reverse=True):
    data = sorted(data_by_threads[n_threads])
    ws, perf = zip(*data)
    c = colors.get(n_threads)
    
    # 1. Plot Performance Curves
    line, = ax.plot(ws, perf, 'o-', label=f'{n_threads} Threads', color=c, markersize=4, linewidth=1.5)
    thread_handles.append(line)

    # 2. Add Vertical Aggregate L3 Lines to Plot
    agg_l3_kib = (n_threads / 4) * WS_L3_SEG_MiB * 1024
    ax.axvline(x=agg_l3_kib, color=c, linestyle='--', alpha=0.7, linewidth=1.5)
    
    # 3. Create individual legend entries for the dashed lines
    agg_l3_mib = (n_threads / 4) * WS_L3_SEG_MiB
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
ax.set_title('Jacobi 2D CPU Performance (OpenMP) - Scaling & Cache Analysis', weight='bold', pad=15)
ax.set_xlabel(r'Working Set Size [KiB] ($2 \cdot N^2 \cdot 8$ bytes)', labelpad=12)
ax.set_ylabel('Performance [MLUP/s]', labelpad=12)
ax.grid(True, which="both", ls=":", alpha=0.4)

plt.tight_layout()
fig.savefig("plot_jacobi_cpu_omp.pdf")
print("Updated plot saved to plot_jacobi_cpu_omp.pdf")

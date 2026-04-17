import numpy as np
import matplotlib.pyplot as plt
import glob

# --- Configuration ---
thread_counts = [32, 64, 128, 256]
kernels = ['pull', 'push', 'halopush']
dynidcs_map = {0: 'static', 1: 'dynamic'}
bindings = ['close', 'spread']
colors = {'pull': '#1f77b4', 'push': '#ff7f0e', 'halopush': '#2ca02c'}

# --- Create Plots ---
# Two figures: one for performance, one for bandwidth
fig_perf, axes_perf = plt.subplots(2, 2, figsize=(18, 14), sharex=True, sharey=True)
fig_bw, axes_bw = plt.subplots(2, 2, figsize=(18, 14), sharex=True, sharey=True)

axes_perf = axes_perf.flatten()
axes_bw = axes_bw.flatten()

# --- Load and Plot Data ---
for i, nt in enumerate(thread_counts):
    ax_p = axes_perf[i]
    ax_b = axes_bw[i]

    for bind in bindings:
        # Find the correct data file for the binding
        filepath = glob.glob(f'benchmark_stencil_2d_5p_{bind}_*.dat')[0]
        
        # Load the entire dataset
        data = np.genfromtxt(filepath, dtype=None, names=True, encoding='utf-8')

        for kernel in kernels:
            for dyn_val, dyn_name in dynidcs_map.items():
                
                # Filter data for the current combination
                mask = (data['kernel'] == kernel) & (data['dynidcs'] == dyn_val) & (data['n_th'] == nt)
                
                if not np.any(mask):
                    continue

                subset = data[mask]
                
                linestyle = '--' if dyn_name == 'dynamic' else '-'
                label = f'{kernel} {dyn_name} ({bind})'
                
                # Performance (GFLOP/s)
                ax_p.plot(subset['ws'], subset['perf'], color=colors[kernel], linestyle=linestyle, label=label, alpha=0.8)
                
                # Bandwidth (GB/s)
                ax_b.plot(subset['ws'], subset['stencil_bw'], color=colors[kernel], linestyle=linestyle, label=label, alpha=0.8)

    for ax, title_prefix in zip([ax_p, ax_b], ["Performance", "Bandwidth"]):
        ax.set_title(f'{title_prefix} for {nt} Threads')
        ax.set_xscale('log')
        ax.set_yscale('log')
        ax.set_xlabel('Working Set Size (MiB)')
        ax.grid(True, which='both', linestyle=':')
        ax.legend(fontsize='x-small')
    ax_p.set_ylabel('GFLOP/s')
    ax_b.set_ylabel('Stencil Bandwidth (GB/s)')


fig_perf.suptitle('Stencil Performance Comparison', fontsize=16)
fig_perf.tight_layout(rect=[0, 0, 1, 0.96])
fig_perf.savefig('stencil_perf.pdf')

fig_bw.suptitle('Stencil Bandwidth Comparison', fontsize=16)
fig_bw.tight_layout(rect=[0, 0, 1, 0.96])
fig_bw.savefig('stencil_bw.pdf')

print("Plots saved to stencil_perf.pdf and stencil_bw.pdf")

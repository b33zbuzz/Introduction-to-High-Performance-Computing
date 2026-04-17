import numpy as np
import matplotlib.pyplot as plt
import glob

dynidcs_map = {0: 'static', 1: 'dynamic'}
bindings = ['close', 'spread']

# --- Create Plot ---
fig, axes = plt.subplots(1, 2, figsize=(18, 7), sharey=True)

for i, (dyn_val, dyn_name) in enumerate(dynidcs_map.items()):
    ax = axes[i]
    for bind in bindings:
        filepath = glob.glob(f'benchmark_cg_{bind}_*.dat')[0]
        data = np.genfromtxt(filepath, dtype=None, names=True, encoding='utf-8')
        
        mask = (data['dynidcs'] == dyn_val)
        subset = data[mask]
        
        # Get unique thread counts and sort them
        thread_counts = np.unique(subset['n_th'])
        
        # Plot the largest working set size for each thread count
        perf_data = []
        for nt in thread_counts:
            nt_mask = (subset['n_th'] == nt)
            # Find performance for the max working set for this thread count
            max_ws_idx = np.argmax(subset[nt_mask]['ws'])
            perf_data.append(subset[nt_mask][max_ws_idx]['perf'])

        linestyle = '--' if bind == 'spread' else '-'
        ax.plot(thread_counts, perf_data, 'o', linestyle=linestyle, label=f'{bind}')

    ax.set_title(f'CG Solver Performance ({dyn_name} indices)')
    ax.set_xlabel('Number of Threads')
    ax.grid(True, which='both', linestyle=':')
    ax.legend()

axes[0].set_ylabel('Performance (GFLOP/s)')
plt.tight_layout()
fig.savefig('cg_scaling.pdf')
print("Plot saved to cg_scaling.pdf")

import numpy as np
import matplotlib.pyplot as plt

thread_counts = [1, 4, 16, 64]
bindings = ['close', 'spread']
fig, axes = plt.subplots(1, 2, figsize=(18, 7), sharey=True)

# Plot First-Touch (baseline) data on both axes
for nt in thread_counts:
    data_ft = np.loadtxt(f'data/nt{nt}_spread_vec_add_first_touch.txt', skiprows=1, usecols=(1, 4))
    axes[0].plot(data_ft[:, 0], data_ft[:, 1], ':', color='grey', label=f'{nt} thr (first-touch)' if nt==1 else None)
    axes[1].plot(data_ft[:, 0], data_ft[:, 1], ':', color='grey', label=f'{nt} thr (first-touch)' if nt==1 else None)

# Plot Coarse-Grained data
for bind, ax in zip(bindings, axes):
    for nt in thread_counts:
        try:
            data_coarse = np.loadtxt(f'data/nt{nt}_{bind}_vec_add_coarse.txt', skiprows=1, usecols=(1, 4))
            ax.plot(data_coarse[:, 0], data_coarse[:, 1], '-', label=f'{nt} thr (coarse)')
        except FileNotFoundError:
            print(f"Skipping missing file for coarse plot: nt{nt}_{bind}")

    ax.set_title(f'OMP_PROC_BIND={bind}')
    ax.set_xscale('log'); ax.set_yscale('log'); ax.grid(True, which="both", ls=":"); ax.legend();
    ax.set_xlabel('Working Set Size (KiB)'); ax.set_ylabel('Bandwidth (GB/s)');

plt.tight_layout()
fig.savefig("vec_add_coarse_comparison.pdf")

import numpy as np
import matplotlib.pyplot as plt

thread_counts = [1, 2, 4]
bindings = ['close', 'spread']
fig, axes = plt.subplots(1, 2, figsize=(18, 7), sharex=True)
    
for bind in bindings:
    for nt in thread_counts:
        filepath = f'data/nt{nt}_{bind}_vec_add_plain.txt'
        data = np.loadtxt(filepath, skiprows=1, usecols=(1, 4))
        style = '--' if bind == 'close' else '-'
        axes[0].plot(data[:, 0], data[:, 1], linestyle=style, label=f'{nt} thr ({bind})')
        axes[1].plot(data[:, 0], data[:, 1], linestyle=style, label=f'{nt} thr ({bind})')

axes[0].set_title('Bandwidth vs. Working Set (Linear Scale)')
axes[1].set_title('Bandwidth vs. Working Set (Log Scale)')
for ax in axes:
    ax.set_xscale('log')
    ax.set_xlabel('Working Set Size (KiB)')
    ax.set_ylabel('Effective Memory Bandwidth (GB/s)')
    ax.grid(True, which="both", ls=":")
    ax.legend()
axes[1].set_yscale('log')
  
plt.tight_layout()
fig.savefig("vec_add_plain_1-4_threads.pdf")
print("Plot saved to vec_add_plain_1-4_threads.pdf")

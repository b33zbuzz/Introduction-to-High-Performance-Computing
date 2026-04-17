import numpy as np
import matplotlib.pyplot as plt

kernels = ["copy", "scale", "add", "triad"]
bindings = ['close', 'spread']
thread_counts = [1, 2, 4, 8, 16, 32, 64, 128]
fig, axes = plt.subplots(2, 2, figsize=(18, 14), sharex=True)
axes = axes.flatten()

for i, kernel in enumerate(kernels):
    ax = axes[i]
    for bind in bindings:
        bandwidths = []
        for nt in thread_counts:
            try:
                filepath = f'data/{kernel}_nt{nt}_{bind}.txt'
                # Find the LAST line of the file, which corresponds to the largest working set
                with open(filepath, 'r') as f:
                    last_line = f.readlines()[-1]
                # The bandwidth is the last value on that line
                bw = float(last_line.split()[-1])
                bandwidths.append(bw)
            except (FileNotFoundError, IndexError):
                bandwidths.append(np.nan) # Append NaN if file or data is missing
        
        style = '--' if bind == 'close' else '-'
        ax.plot(thread_counts, bandwidths, 'o', linestyle=style, label=f'{bind}')
    
    ax.set_title(f'Kernel: {kernel.capitalize()}')
    ax.set_xlabel('Number of Threads')
    ax.set_ylabel('Bandwidth in Streaming Region (GB/s)')
    ax.grid(True, which="both", ls=":")
    ax.legend()
    ax.set_xticks(thread_counts)

plt.tight_layout()
fig.savefig("stream_parallel_scaling.pdf")

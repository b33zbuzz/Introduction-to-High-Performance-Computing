import numpy as np
import matplotlib.pyplot as plt

def create_plot(thread_counts, filename):
    fig, axes = plt.subplots(1, 2, figsize=(18, 7), sharex=True)
    bindings = ['close', 'spread']
    
    for bind in bindings:
        for nt in thread_counts:
            try:
                filepath = f'data/nt{nt}_{bind}_vec_add_plain.txt'
                data = np.loadtxt(filepath, skiprows=1, usecols=(1, 4))
                style = '--' if bind == 'close' else '-'
                axes[0].plot(data[:, 0], data[:, 1], linestyle=style, label=f'{nt} thr ({bind})', alpha=0.8)
                axes[1].plot(data[:, 0], data[:, 1], linestyle=style, label=f'{nt} thr ({bind})', alpha=0.8)
            except FileNotFoundError:
                print(f"Skipping missing file: {filepath}")

    axes[0].set_title(f'Bandwidth ({",".join(map(str, thread_counts))} Threads, Linear Scale)')
    axes[1].set_title(f'Bandwidth ({",".join(map(str, thread_counts))} Threads, Log Scale)')
    for ax in axes:
        ax.set_xscale('log')
        ax.set_xlabel('Working Set Size (KiB)')
        ax.set_ylabel('Effective Memory Bandwidth (GB/s)')
        ax.grid(True, which="both", ls=":")
        ax.legend(fontsize='small')
    axes[1].set_yscale('log')
    
    plt.tight_layout()
    fig.savefig(filename)
    print(f"Plot saved to {filename}")


create_plot([4, 8, 16, 32], "vec_add_plain_4-32_threads.pdf")
create_plot([32, 64, 128, 256], "vec_add_plain_32-256_threads.pdf")

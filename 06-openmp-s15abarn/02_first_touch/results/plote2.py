import numpy as np
import matplotlib.pyplot as plt

thread_counts = [1, 2, 4, 8, 16, 32, 64, 128, 256]
bindings = ['close', 'spread']
fig, ax = plt.subplots(figsize=(10, 7))

for bind in bindings:
    for nt in thread_counts:
        try:
            data_plain = np.loadtxt(f'data/nt{nt}_{bind}_vec_add_plain.txt', skiprows=1, usecols=(1, 4))
            data_ft = np.loadtxt(f'data/nt{nt}_{bind}_vec_add_first_touch.txt', skiprows=1, usecols=(1, 4))
            # Calculate speedup = B_first_touch / B_naive
            speedup = data_ft[:, 1] / data_plain[:, 1]
            style = '--' if bind == 'close' else '-'
            ax.plot(data_ft[:, 0], speedup, linestyle=style, label=f'{nt} thr ({bind})')
        except FileNotFoundError:
            continue

ax.set_xscale('log')
ax.set_title('Speedup from First-Touch Initialization')
ax.set_xlabel('Working Set Size (KiB)')
ax.set_ylabel('Speedup (B_first_touch / B_naive)')
ax.axhline(y=1.0, color='black', linestyle=':')
ax.grid(True, which="both", ls=":")
ax.legend(fontsize='small')
plt.tight_layout()
fig.savefig("vec_add_first_touch_speedup.pdf")

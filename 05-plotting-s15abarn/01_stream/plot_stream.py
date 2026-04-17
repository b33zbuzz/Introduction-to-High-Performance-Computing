import numpy as np
import matplotlib.pyplot as plt

L1_CACHE_KIB = 32
L2_CACHE_KIB = 512
L3_CACHE_KIB = 16 * 1024

# Opening Files
files = {
    "Copy": "data/copy.txt",
    "Scale": "data/scale.txt",
    "Add": "data/add.txt",
    "Triad": "data/triad.txt"
}

fig, ax = plt.subplots(figsize=(12, 8))

# Reading Data and Plotting
for label, filepath in files.items():
    # Load data, SKIPPING THE FIRST ROW (HEADER)
    data = np.loadtxt(filepath, skiprows=1, usecols=(2, 5))
    working_set_kib = data[:, 0] / 1024  # Convert bytes to KiB
    bandwidth_gbs = data[:, 1] / 1000   # Convert MB/s to GB/s

    ax.plot(working_set_kib, bandwidth_gbs, 'o-', label=label, markersize=4)

# Adding Cache Size Lines
ax.axvline(x=L1_CACHE_KIB, color='grey', linestyle='--', label=f'L1 Cache ({L1_CACHE_KIB} KiB)')
ax.axvline(x=L2_CACHE_KIB, color='dimgrey', linestyle='--', label=f'L2 Cache ({L2_CACHE_KIB} KiB)')
ax.axvline(x=L3_CACHE_KIB, color='black', linestyle='--', label=f'L3 Cache ({16} MiB)')

ax.set_xscale('log')
ax.set_yscale('log')
ax.set_title('STREAM Benchmark Performance on JURECA-DC')
ax.set_xlabel('Working Set Size (KiB)')
ax.set_ylabel('Effective Memory Bandwidth (GB/s)')
ax.grid(True, which="both", ls=":")
ax.legend()
plt.tight_layout()

# Saving the Plot
fig.savefig("stream.pdf")
print("Plot saved to stream.pdf")

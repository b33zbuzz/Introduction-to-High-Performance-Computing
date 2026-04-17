import numpy as np
import matplotlib.pyplot as plt
fig, ax = plt.subplots(figsize=(10, 7))

# Load non-OpenMP data
data_no_omp = np.loadtxt('data/nt1_no_openmp_vec_add_plain.txt', skiprows=1, usecols=(1, 4))
ax.plot(data_no_omp[:, 0], data_no_omp[:, 1], 'o-', label='Sequential (No OpenMP)')

# Load OpenMP data with 1 thread
data_omp1 = np.loadtxt('data/nt1_spread_vec_add_plain.txt', skiprows=1, usecols=(1, 4))
ax.plot(data_omp1[:, 0], data_omp1[:, 1], 's-', label='Parallel (1 Thread)')

ax.set_xscale('log')
ax.set_yscale('log')
ax.set_title('Single Thread Performance: OpenMP Overhead')
ax.set_xlabel('Working Set Size (KiB)')
ax.set_ylabel('Effective Memory Bandwidth (GB/s)')
ax.grid(True, which="both", ls=":")
ax.legend()
plt.tight_layout()
fig.savefig("vec_add_nt1_plain.pdf")
print("Plot saved to vec_add_nt1_plain.pdf")

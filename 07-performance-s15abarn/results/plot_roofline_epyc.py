import numpy as np
import matplotlib.pyplot as plt
from matplotlib.ticker import FuncFormatter

# formatter for labels on x-axis
def power_of_two_formatter(x, pos):
    if x >= 1:
        return f'{int(x)}'
    elif x > 0:
        denominator = 1/x
        return f'1/{int(round(denominator))}'
    return str(x)

# AMD EPYC 7742 Specs from PDF
peak_fp64 = 4608  # GFLOP/s
bw_dram = 409.6   # GB/s
bw_l3 = 2304      # GB/s
bw_l2 = 9216      # GB/s

fig, ax = plt.subplots(figsize=(12, 8))
ax.set_xscale('log', base=2)
ax.set_yscale('log', base=2)
ax.set_title('Roofline Model for AMD EPYC 7742 (Dual Socket)')
ax.set_xlabel('Arithmetic Intensity (FLOP/Byte)')
ax.set_ylabel('Performance (GFLOP/s)')
ax.grid(True, which='both', linestyle=':')

# x-axis (Arithmetic Intensity)
ai = np.logspace(-6, 7, 100, base=2) # This is already base 2, which is perfect

# Diagonal lines
ax.plot(ai, bw_dram * ai, linestyle='--', label=f'DRAM BW ({bw_dram} GB/s)', color='red')
ax.plot(ai, bw_l3 * ai, linestyle='--', label=f'L3 BW ({bw_l3} GB/s)', color='green')
ax.plot(ai, bw_l2 * ai, linestyle='--', label=f'L2 BW ({bw_l2} GB/s)', color='blue')

# Plot Horizontal Compute Ceiling
ax.axhline(y=peak_fp64, linestyle='-', color='black', label=f'Peak FP64 ({peak_fp64} GFLOP/s)')

# Calculate and Plot Ridge Points
ridge_dram = peak_fp64 / bw_dram
ridge_l3 = peak_fp64 / bw_l3
ridge_l2 = peak_fp64 / bw_l2

ymin = ax.get_ylim()[0]
ax.plot([ridge_dram, ridge_dram], [ymin, peak_fp64], linestyle=':', color='red', label=f'DRAM Ridge Point ({ridge_dram:.2f})')
ax.plot([ridge_l3, ridge_l3], [ymin, peak_fp64], linestyle=':', color='green', label=f'L3 Ridge Point ({ridge_l3:.2f})')
ax.plot([ridge_l2, ridge_l2], [ymin, peak_fp64], linestyle=':', color='blue', label=f'L2 Ridge Point ({ridge_l2:.2f})')

# Final Formatting
ax.xaxis.set_major_formatter(FuncFormatter(power_of_two_formatter))
ax.legend()
ax.set_xlim(1/64, 128)
ax.set_ylim(2**3, 2**15)
plt.tight_layout()
fig.savefig('roofline_epyc7742.pdf')
print("Plot saved.")

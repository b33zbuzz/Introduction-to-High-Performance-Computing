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

# NVIDIA A100 Specs from PDF
peak_fp64_regular = 9746  # GFLOP/s
peak_fp64_tensor = 19490 # GFLOP/s
bw_hbm = 1555           # GB/s (HBM memory)

fig, ax = plt.subplots(figsize=(12, 8))
ax.set_xscale('log', base=2)
ax.set_yscale('log', base=2)
ax.set_title('Roofline Model for NVIDIA A100')
ax.set_xlabel('Arithmetic Intensity (FLOP/Byte)')
ax.set_ylabel('Performance (GFLOP/s)')
ax.grid(True, which='both', linestyle=':')

# x-axis (Arithmetic Intensity)
ai = np.logspace(-6, 7, 100, base=2)

# diagonal bandwidth line
ax.plot(ai, bw_hbm * ai, linestyle='--', label=f'HBM BW ({bw_hbm} GB/s)', color='gray')

# horizontal compute ceilings
ax.axhline(y=peak_fp64_regular, linestyle='-', color='purple', label=f'Peak FP64 Regular ({peak_fp64_regular} GFLOP/s)')
ax.axhline(y=peak_fp64_tensor, linestyle='-', color='orange', label=f'Peak FP64 Tensor Core ({peak_fp64_tensor} GFLOP/s)')

# Calculate and Plot Ridge Points
ridge_regular = peak_fp64_regular / bw_hbm
ridge_tensor = peak_fp64_tensor / bw_hbm

ax.set_ylim(2**3, 2**15)
ymin = ax.get_ylim()[0]
ax.plot([ridge_regular, ridge_regular], [ymin, peak_fp64_regular], linestyle=':', color='purple', label=f'Regular Ridge Point ({ridge_regular:.2f})')
ax.plot([ridge_tensor, ridge_tensor], [ymin, peak_fp64_tensor], linestyle=':', color='orange', label=f'Tensor Ridge Point ({ridge_tensor:.2f})')

ax.xaxis.set_major_formatter(FuncFormatter(power_of_two_formatter))
ax.legend()
ax.set_xlim(1/64, 128)
plt.tight_layout()
fig.savefig('roofline_a100.pdf')
print("Plot saved.")

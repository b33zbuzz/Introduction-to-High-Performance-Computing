import numpy as np
import matplotlib.pyplot as plt
from matplotlib.ticker import FuncFormatter
import glob
import os

# --- Custom formatter for nice power-of-two labels ---
def power_of_two_formatter(x, pos):
    if x < 1:
        denominator = 1 / x
        if np.isclose(denominator, round(denominator)): return f'1/{int(round(denominator))}'
    if np.isclose(x, round(x)): return f'{int(round(x))}'
    return f'{x:.2f}'

# --- Hardware Specs ---
peak_fp64_regular = 9746
peak_fp64_tensor = 19490
bw_hbm = 1555

# --- Setup 3 subplots vertically (NO shared x-axis) ---
fig, axes = plt.subplots(3, 1, figsize=(18, 32))

# --- File mapping and style guide ---
filename_map = {
    'daxpby_14343281.txt': {'base': 'daxpby', 'variant': 'naive'},
    'daxpby_kokkos_kernels_14343281.txt': {'base': 'daxpby', 'variant': 'kokkos'},
    'dgemv_14343282.txt': {'base': 'dgemv', 'variant': 'naive'},
    'dgemv_kokkos_kernels_14343282.txt': {'base': 'dgemv', 'variant': 'kokkos'},
    'dgemm_naive_14343283.txt': {'base': 'dgemm', 'variant': 'naive'},
    'dgemm_md_14343283.txt': {'base': 'dgemm', 'variant': 'md'},
    'dgemm_loop_interchange_14343283.txt': {'base': 'dgemm', 'variant': 'loop_interchange'},
    'dgemm_kokkos_kernels_14343283.txt': {'base': 'dgemm', 'variant': 'kokkos'}
}
style_guide = {
    'daxpby_naive': {'color': 'cyan', 'marker': 'o', 'linestyle': '-'},
    'daxpby_kokkos': {'color': 'magenta', 'marker': 's', 'linestyle': '--'},
    'dgemv_naive': {'color': 'cyan', 'marker': 'o', 'linestyle': '-'},
    'dgemv_kokkos': {'color': 'magenta', 'marker': 's', 'linestyle': '--'},
    'dgemm_naive': {'color': 'brown', 'marker': 'x', 'linestyle': ':'},
    'dgemm_md': {'color': 'yellow', 'marker': 's', 'linestyle': '--'},
    'dgemm_loop_interchange': {'color': 'magenta', 'marker': 'P', 'linestyle': '-.'},
    'dgemm_kokkos': {'color': 'cyan', 'marker': 'o', 'linestyle': '-'}
}
jitter_map = {'naive': 0.95, 'kokkos': 1.05}
theoretical_ai = {'daxpby': 1/8.0, 'dgemv': 1/4.0}

# --- Load and organize data ---
all_data = []
data_files = glob.glob('reference/dc-gpu/*.txt')
for f in data_files:
    fname_short = os.path.basename(f)
    if fname_short in filename_map:
        info = filename_map[fname_short]
        data = np.genfromtxt(f, dtype=None, names=True, encoding='utf-8')
        all_data.append({'info': info, 'data': data})

# --- Create each subplot ---
kernel_types_map = {'daxpby': 0, 'dgemv': 1, 'dgemm': 2}
for plot_item in all_data:
    info = plot_item['info']; data = plot_item['data']
    base_kernel, variant = info['base'], info['variant']
    ax = axes[kernel_types_map[base_kernel]]
    label = f'{base_kernel}_{variant}'; y_gflops = data['gflops']

    if base_kernel == 'dgemm': x_ai = data['size'] / 16.0
    else:
        jitter_factor = jitter_map.get(variant, 1.0)
        x_ai = np.full_like(y_gflops, theoretical_ai[base_kernel] * jitter_factor, dtype=float)
        
    ax.plot(x_ai, y_gflops, **style_guide[label], label=label, alpha=0.9, markersize=8)
    
    if base_kernel != 'dgemm':
        for idx in range(len(data)):
            exponent = int(np.log2(data['size'][idx]))
            text_label = f'2^{exponent}'; ha = 'right' if variant == 'naive' else 'left'
            offset_x = -0.015 if variant == 'naive' else 0.015
            ax.text(x_ai[idx] + offset_x, y_gflops[idx], text_label, fontsize=8, ha=ha, va='center', bbox=dict(boxstyle="round,pad=0.2", fc='white', ec='none', alpha=0.6))

# --- Format all subplots ---
for i, (kernel, ax_idx) in enumerate(kernel_types_map.items()):
    ax = axes[ax_idx]
    ax.set_xscale('log', base=2); ax.set_yscale('log', base=2)
    ax.set_title(f'Kernel Roofline for {kernel.upper()} on NVIDIA A100', fontsize=14)
    ax.set_ylabel('Performance (GFLOP/s)'); ax.grid(True, which='both', linestyle=':')
    if kernel == 'dgemm': ax.set_xlim(1/64, 512)
    else: ax.set_xlim(1/64, 64)
    
    
    ax.set_ylim(2**-2, 2**15) 
    
    ax.set_xlabel('Arithmetic Intensity (FLOP/Byte)'); ax.xaxis.set_major_formatter(FuncFormatter(power_of_two_formatter))

    ai_domain = np.logspace(-6, 9, 200, base=2)
    ax.plot(ai_domain, bw_hbm * ai_domain, linestyle='--', color='gray', alpha=0.7, label='_nolegend_')
    ax.axhline(y=peak_fp64_regular, linestyle='-', color='purple', label='_nolegend_')
    
    ax.legend(loc='lower right')

fig.suptitle('Kernel Roofline Plots for NVIDIA A100', fontsize=18, y=1.0)
plt.tight_layout(rect=[0, 0, 1, 0.99])
fig.savefig('roofline_kernels_a100.pdf')
print("Plot saved to roofline_kernels_a100.pdf")

#!/usr/bin/env python3
"""
generate performance evaluation graphs for sorting algorithms,
creates 3 publication-quality PNG charts from benchmark data,
"""

import matplotlib.pyplot as plt
import matplotlib.patches as mpatches
import numpy as np

# set professional style
plt.style.use('seaborn-v0_8-darkgrid')
DPI = 300

# benchmark data collected from runs
# format: {array_size: {algorithm: {threads: time}}}
benchmark_data = {
    10000: {
        'Sequential Bubble': {1: 0.152},
        'Parallel Bubble': {1: 0.152, 2: 0.220, 4: 0.175, 8: 0.210},
        'Sequential Merge': {1: 0.0016},
        'Parallel Merge': {1: 0.0016, 2: 0.0014, 4: 0.0009, 8: 0.0012}
    },
    50000: {
        'Sequential Bubble': {1: 4.583},
        'Parallel Bubble': {1: 4.583, 2: 2.424, 4: 1.863, 8: 2.415},
        'Sequential Merge': {1: 0.0089},
        'Parallel Merge': {1: 0.0089, 2: 0.0050, 4: 0.0032, 8: 0.0048}
    },
    100000: {
        'Sequential Bubble': {1: 20.782},
        'Parallel Bubble': {1: 20.782, 2: 10.645, 4: 7.111, 8: 10.236},
        'Sequential Merge': {1: 0.01716},
        'Parallel Merge': {1: 0.01716, 2: 0.00988, 4: 0.00567, 8: 0.00821}
    }
}

# ============================================================================
# graph 1: execution time comparison (all 4 algorithms vs array size)
# ============================================================================
fig1, ax1 = plt.subplots(figsize=(10, 6))

array_sizes = [10000, 50000, 100000]
array_labels = ['10K', '50K', '100K']

# extract data for single-thread execution (fair comparison)
seq_bubble_times = [benchmark_data[size]['Sequential Bubble'][1] for size in array_sizes]
seq_merge_times = [benchmark_data[size]['Sequential Merge'][1] for size in array_sizes]
par_bubble_times = [benchmark_data[size]['Parallel Bubble'][4] for size in array_sizes]
par_merge_times = [benchmark_data[size]['Parallel Merge'][4] for size in array_sizes]

x = np.arange(len(array_labels))
ax1.plot(x, seq_bubble_times, marker='o', linewidth=2, markersize=8, label='Sequential Bubble Sort', color='#e74c3c')
ax1.plot(x, seq_merge_times, marker='s', linewidth=2, markersize=8, label='Sequential Merge Sort', color='#3498db')
ax1.plot(x, par_bubble_times, marker='^', linewidth=2, markersize=8, label='Parallel Bubble (4 threads)', color='#e67e22')
ax1.plot(x, par_merge_times, marker='d', linewidth=2, markersize=8, label='Parallel Merge (4 threads)', color='#27ae60')

ax1.set_xlabel('Array Size', fontsize=12, fontweight='bold')
ax1.set_ylabel('Execution Time (seconds)', fontsize=12, fontweight='bold')
ax1.set_title('Algorithm Performance: Execution Time vs Array Size', fontsize=14, fontweight='bold')
ax1.set_xticks(x)
ax1.set_xticklabels(array_labels)
ax1.legend(fontsize=10, loc='upper left')
ax1.grid(True, alpha=0.3)
ax1.set_yscale('log')

plt.tight_layout()
plt.savefig('graph1_execution_time.png', dpi=DPI, bbox_inches='tight')
print("✓ Generated: graph1_execution_time.png")
plt.close()

# ============================================================================
# graph 2: speedup vs thread count (with ideal linear baseline)
# ============================================================================
fig2, (ax2a, ax2b) = plt.subplots(1, 2, figsize=(14, 6))

thread_counts = [1, 2, 4, 8]

# 100K array for clearer speedup trends
seq_bubble_time = benchmark_data[100000]['Sequential Bubble'][1]
seq_merge_time = benchmark_data[100000]['Sequential Merge'][1]

bubble_times_par = [benchmark_data[100000]['Parallel Bubble'][t] for t in thread_counts]
merge_times_par = [benchmark_data[100000]['Parallel Merge'][t] for t in thread_counts]

bubble_speedup = [seq_bubble_time / t for t in bubble_times_par]
merge_speedup = [seq_merge_time / t for t in merge_times_par]

# ideal linear speedup (reference line)
ideal_speedup = thread_counts

# bubble sort speedup
ax2a.plot(thread_counts, bubble_speedup, marker='o', linewidth=2.5, markersize=10, label='Parallel Bubble Sort', color='#e74c3c')
ax2a.plot(thread_counts, ideal_speedup, 'k--', linewidth=2, label='Ideal Linear Speedup', alpha=0.7)
ax2a.set_xlabel('Thread Count', fontsize=12, fontweight='bold')
ax2a.set_ylabel('Speedup Factor', fontsize=12, fontweight='bold')
ax2a.set_title('Bubble Sort: Speedup vs Thread Count\n(100K array)', fontsize=12, fontweight='bold')
ax2a.set_xticks(thread_counts)
ax2a.legend(fontsize=10)
ax2a.grid(True, alpha=0.3)
ax2a.set_ylim([0, max(ideal_speedup) * 1.1])

# merge sort speedup
ax2b.plot(thread_counts, merge_speedup, marker='s', linewidth=2.5, markersize=10, label='Parallel Merge Sort', color='#3498db')
ax2b.plot(thread_counts, ideal_speedup, 'k--', linewidth=2, label='Ideal Linear Speedup', alpha=0.7)
ax2b.set_xlabel('Thread Count', fontsize=12, fontweight='bold')
ax2b.set_ylabel('Speedup Factor', fontsize=12, fontweight='bold')
ax2b.set_title('Merge Sort: Speedup vs Thread Count\n(100K array)', fontsize=12, fontweight='bold')
ax2b.set_xticks(thread_counts)
ax2b.legend(fontsize=10)
ax2b.grid(True, alpha=0.3)
ax2b.set_ylim([0, max(ideal_speedup) * 1.1])

plt.tight_layout()
plt.savefig('graph2_speedup.png', dpi=DPI, bbox_inches='tight')
print("✓ Generated: graph2_speedup.png")
plt.close()

# ============================================================================
# graph 3: efficiency vs thread count (bar chart)
# ============================================================================
fig3, ax3 = plt.subplots(figsize=(10, 6))

# efficiency = (speedup / thread count) * 100%
thread_counts_calc = [2, 4, 8]
bubble_efficiency = [(bubble_speedup[i] / thread_counts[i]) * 100 for i in range(1, 4)]
merge_efficiency = [(merge_speedup[i] / thread_counts[i]) * 100 for i in range(1, 4)]

x_pos = np.arange(len(thread_counts_calc))
width = 0.35

bars1 = ax3.bar(x_pos - width/2, bubble_efficiency, width, label='Parallel Bubble Sort', color='#e74c3c', alpha=0.8)
bars2 = ax3.bar(x_pos + width/2, merge_efficiency, width, label='Parallel Merge Sort', color='#3498db', alpha=0.8)

# add value labels on bars
for bars in [bars1, bars2]:
    for bar in bars:
        height = bar.get_height()
        ax3.text(bar.get_x() + bar.get_width()/2., height,
                f'{height:.1f}%', ha='center', va='bottom', fontsize=9, fontweight='bold')

ax3.set_xlabel('Thread Count', fontsize=12, fontweight='bold')
ax3.set_ylabel('Efficiency (%)', fontsize=12, fontweight='bold')
ax3.set_title('Parallel Algorithm Efficiency vs Thread Count\n(100K array)', fontsize=14, fontweight='bold')
ax3.set_xticks(x_pos)
ax3.set_xticklabels([f'{t}T' for t in thread_counts_calc])
ax3.legend(fontsize=10)
ax3.grid(True, alpha=0.3, axis='y')
ax3.set_ylim([0, 120])
ax3.axhline(y=100, color='k', linestyle='--', linewidth=1, alpha=0.5, label='Perfect Efficiency')

plt.tight_layout()
plt.savefig('graph3_efficiency.png', dpi=DPI, bbox_inches='tight')
print("✓ Generated: graph3_efficiency.png")
plt.close()

# ============================================================================
# summary
# ============================================================================
print("\n" + "="*60)
print("GRAPH GENERATION COMPLETE")
print("="*60)
print("\nGenerated files:")
print("  1. graph1_execution_time.png - Execution time comparison")
print("  2. graph2_speedup.png       - Speedup vs thread count")
print("  3. graph3_efficiency.png    - Efficiency analysis")
print("\nAll graphs are publication-quality (300 DPI PNG format).")
print("Ready to embed in your evaluation section (Section 4.2).")
print("="*60)

#!/usr/bin/env python3
"""
Advanced Graph Generation for Parallel Sorting Benchmark Results
Generates publication-quality performance analysis graphs
"""

import csv
import matplotlib.pyplot as plt
import matplotlib.patches as mpatches
from matplotlib.ticker import MaxNLocator
import numpy as np
from collections import defaultdict

def load_benchmark_data(filename):
    """Load benchmark results from CSV file"""
    data = {
        'bubble': defaultdict(list),
        'merge': defaultdict(list)
    }
    
    try:
        with open(filename, 'r') as f:
            reader = csv.DictReader(f)
            for row in reader:
                algo = row['Algorithm'].lower()
                key = 'bubble' if 'bubble' in algo else 'merge'
                
                result = {
                    'threads': int(row['ThreadCount']),
                    'time': float(row['ExecutionTime']),
                    'speedup': float(row['Speedup']),
                    'efficiency': float(row['Efficiency']),
                    'array_size': int(row['ArraySize']),
                    'verified': int(row['Verified'])
                }
                
                size_key = result['array_size']
                data[key][size_key].append(result)
        
        return data
    except FileNotFoundError:
        print(f"Error: {filename} not found. Run 'make test-advanced' first.")
        return None

def plot_speedup_comparison(data, output_file='speedup_analysis.png'):
    """Create speedup curves for both algorithms across array sizes"""
    fig, axes = plt.subplots(2, 3, figsize=(15, 10))
    fig.suptitle('Speedup Analysis: Parallel vs Sequential Execution', 
                 fontsize=16, fontweight='bold', y=1.00)
    
    array_sizes = sorted(data['bubble'].keys())
    
    for idx, size in enumerate(array_sizes):
        ax = axes[idx // 3, idx % 3]
        
        # Plot Bubble Sort speedup
        bubble_results = sorted(data['bubble'][size], key=lambda x: x['threads'])
        threads_b = [r['threads'] for r in bubble_results if r['threads'] > 1]
        speedup_b = [r['speedup'] for r in bubble_results if r['threads'] > 1]
        
        # Plot Merge Sort speedup
        merge_results = sorted(data['merge'][size], key=lambda x: x['threads'])
        threads_m = [r['threads'] for r in merge_results if r['threads'] > 1]
        speedup_m = [r['speedup'] for r in merge_results if r['threads'] > 1]
        
        # Ideal linear speedup line
        if threads_b:
            max_threads = max(threads_b)
            ideal_threads = list(range(1, max_threads + 1))
            ideal_speedup = ideal_threads
            ax.plot(ideal_threads, ideal_speedup, 'k--', linewidth=2, label='Ideal (Linear)', alpha=0.7)
        
        ax.plot(threads_b, speedup_b, 'o-', linewidth=2.5, markersize=8, label='Bubble Sort', color='#FF6B6B')
        ax.plot(threads_m, speedup_m, 's-', linewidth=2.5, markersize=8, label='Merge Sort', color='#4ECDC4')
        
        ax.set_xlabel('Number of Threads', fontweight='bold')
        ax.set_ylabel('Speedup (T_seq / T_par)', fontweight='bold')
        ax.set_title(f'Array Size: {size:,} elements', fontweight='bold')
        ax.grid(True, alpha=0.3)
        ax.legend(loc='best')
        ax.set_xlim(0.5, max(threads_b) + 0.5 if threads_b else 13)
        ax.xaxis.set_major_locator(MaxNLocator(integer=True))
    
    plt.tight_layout()
    plt.savefig(output_file, dpi=300, bbox_inches='tight')
    print(f"✓ Saved: {output_file}")
    plt.close()

def plot_efficiency_curves(data, output_file='efficiency_analysis.png'):
    """Plot efficiency (speedup / threads) curves"""
    fig, axes = plt.subplots(2, 3, figsize=(15, 10))
    fig.suptitle('Parallel Efficiency: Utilization of Available Cores', fontsize=16, fontweight='bold', y=1.00)
    
    array_sizes = sorted(data['bubble'].keys())
    
    for idx, size in enumerate(array_sizes):
        ax = axes[idx // 3, idx % 3]
        
        bubble_results = sorted(data['bubble'][size], key=lambda x: x['threads'])
        merge_results = sorted(data['merge'][size], key=lambda x: x['threads'])
        
        threads_b = [r['threads'] for r in bubble_results if r['threads'] > 1]
        efficiency_b = [r['efficiency'] for r in bubble_results if r['threads'] > 1]
        
        threads_m = [r['threads'] for r in merge_results if r['threads'] > 1]
        efficiency_m = [r['efficiency'] for r in merge_results if r['threads'] > 1]
        
        ax.axhline(y=100, color='k', linestyle='--', linewidth=2, label='Perfect Efficiency (100%)', alpha=0.7)
        ax.axhline(y=80, color='gray', linestyle=':', linewidth=1.5, label='Good Threshold (80%)', alpha=0.5)
        
        ax.plot(threads_b, efficiency_b, 'o-', linewidth=2.5, markersize=8, label='Bubble Sort', color='#FF6B6B')
        ax.plot(threads_m, efficiency_m, 's-', linewidth=2.5, markersize=8, label='Merge Sort', color='#4ECDC4')
        
        ax.set_xlabel('Number of Threads', fontweight='bold')
        ax.set_ylabel('Efficiency (%)', fontweight='bold')
        ax.set_title(f'Array Size: {size:,} elements', fontweight='bold')
        ax.grid(True, alpha=0.3)
        ax.legend(loc='best', fontsize=9)
        ax.set_ylim(0, 120)
        ax.set_xlim(0.5, max(threads_b) + 0.5 if threads_b else 13)
        ax.xaxis.set_major_locator(MaxNLocator(integer=True))
    
    plt.tight_layout()
    plt.savefig(output_file, dpi=300, bbox_inches='tight')
    print(f"✓ Saved: {output_file}")
    plt.close()

def plot_execution_time_comparison(data, output_file='execution_time.png'):
    """Compare execution times for different array sizes"""
    fig, axes = plt.subplots(1, 2, figsize=(14, 6))
    fig.suptitle('Execution Time Comparison: Sequential vs Parallel', fontsize=16, fontweight='bold')
    
    array_sizes = sorted(data['bubble'].keys())
    x_pos = np.arange(len(array_sizes))
    width = 0.15
    
    # Bubble Sort
    ax = axes[0]
    for thread_idx, threads in enumerate([1, 2, 4, 6, 8, 12]):
        times = []
        for size in array_sizes:
            results = [r['time'] for r in data['bubble'][size] if r['threads'] == threads]
            times.append(results[0] if results else 0)
        
        ax.bar(x_pos + (thread_idx - 2.5) * width, times, width, label=f'{threads} thread{"s" if threads > 1 else ""}')
    
    ax.set_xlabel('Array Size', fontweight='bold')
    ax.set_ylabel('Execution Time (seconds)', fontweight='bold')
    ax.set_title('Bubble Sort Performance', fontweight='bold')
    ax.set_xticks(x_pos)
    ax.set_xticklabels([f'{s:,}' for s in array_sizes], rotation=45)
    ax.legend(fontsize=9)
    ax.grid(True, alpha=0.3, axis='y')
    
    # Merge Sort
    ax = axes[1]
    for thread_idx, threads in enumerate([1, 2, 4, 6, 8, 12]):
        times = []
        for size in array_sizes:
            results = [r['time'] for r in data['merge'][size] if r['threads'] == threads]
            times.append(results[0] if results else 0)
        
        ax.bar(x_pos + (thread_idx - 2.5) * width, times, width, label=f'{threads} thread{"s" if threads > 1 else ""}')
    
    ax.set_xlabel('Array Size', fontweight='bold')
    ax.set_ylabel('Execution Time (seconds)', fontweight='bold')
    ax.set_title('Merge Sort Performance', fontweight='bold')
    ax.set_xticks(x_pos)
    ax.set_xticklabels([f'{s:,}' for s in array_sizes], rotation=45)
    ax.legend(fontsize=9)
    ax.grid(True, alpha=0.3, axis='y')
    
    plt.tight_layout()
    plt.savefig(output_file, dpi=300, bbox_inches='tight')
    print(f"✓ Saved: {output_file}")
    plt.close()

def plot_scalability_analysis(data, output_file='scalability.png'):
    """Analyze strong scaling (fixed problem size, increasing threads)"""
    fig, axes = plt.subplots(1, 2, figsize=(14, 6))
    fig.suptitle('Strong Scaling Analysis: How Performance Improves with More Threads', fontsize=16, fontweight='bold')
    
    # Use largest problem size for strong scaling
    largest_size = max(data['bubble'].keys())
    
    bubble_results = sorted(data['bubble'][largest_size], key=lambda x: x['threads'])
    merge_results = sorted(data['merge'][largest_size], key=lambda x: x['threads'])
    
    # Bubble Sort
    ax = axes[0]
    threads_b = [r['threads'] for r in bubble_results]
    times_b = [r['time'] for r in bubble_results]
    
    ax.plot(threads_b, times_b, 'o-', linewidth=2.5, markersize=10, color='#FF6B6B', label='Bubble Sort')
    ax.fill_between(threads_b, times_b, alpha=0.3, color='#FF6B6B')
    
    ax.set_xlabel('Number of Threads', fontweight='bold')
    ax.set_ylabel('Execution Time (seconds)', fontweight='bold')
    ax.set_title(f'Bubble Sort - Strong Scaling (Array Size: {largest_size:,})', fontweight='bold')
    ax.grid(True, alpha=0.3)
    ax.xaxis.set_major_locator(MaxNLocator(integer=True))
    
    # Merge Sort
    ax = axes[1]
    threads_m = [r['threads'] for r in merge_results]
    times_m = [r['time'] for r in merge_results]
    
    ax.plot(threads_m, times_m, 's-', linewidth=2.5, markersize=10, color='#4ECDC4', label='Merge Sort')
    ax.fill_between(threads_m, times_m, alpha=0.3, color='#4ECDC4')
    
    ax.set_xlabel('Number of Threads', fontweight='bold')
    ax.set_ylabel('Execution Time (seconds)', fontweight='bold')
    ax.set_title(f'Merge Sort - Strong Scaling (Array Size: {largest_size:,})', fontweight='bold')
    ax.grid(True, alpha=0.3)
    ax.xaxis.set_major_locator(MaxNLocator(integer=True))
    
    plt.tight_layout()
    plt.savefig(output_file, dpi=300, bbox_inches='tight')
    print(f"✓ Saved: {output_file}")
    plt.close()

def print_summary_statistics(data):
    """Print summary statistics for the report"""
    print("\n" + "="*70)
    print("SUMMARY STATISTICS FOR REPORT")
    print("="*70 + "\n")
    
    for algo_name, algo_data in [('Bubble Sort', data['bubble']), ('Merge Sort', data['merge'])]:
        print(f"\n{algo_name.upper()}")
        print("-" * 70)
        
        for size in sorted(algo_data.keys()):
            results = sorted(algo_data[size], key=lambda x: x['threads'])
            
            seq_time = results[0]['time']
            best_speedup = max(r['speedup'] for r in results if r['threads'] > 1)
            best_threads = [r['threads'] for r in results if r['speedup'] == best_speedup][0]
            
            print(f"\n  Array Size: {size:,} elements")
            print(f"    Sequential Time:       {seq_time:.6f} seconds")
            print(f"    Best Speedup:          {best_speedup:.2f}x ({best_threads} threads)")
            print(f"    Verification:          {'PASS' if all(r['verified'] for r in results) else 'FAIL'}")

if __name__ == '__main__':
    print("\n╔═══════════════════════════════════════════════════════════════════╗")
    print("║        Advanced Benchmark Graph Generator                        ║")
    print("║    Generating publication-quality performance analysis...       ║")
    print("╚═══════════════════════════════════════════════════════════════════╝\n")
    
    data = load_benchmark_data('benchmark_results.csv')
    
    if data:
        plot_speedup_comparison(data)
        plot_efficiency_curves(data)
        plot_execution_time_comparison(data)
        plot_scalability_analysis(data)
        print_summary_statistics(data)
        
        print("\n" + "="*70)
        print("✓ All graphs generated successfully!")
        print("="*70)
        print("\nGenerated files:")
        print("  • speedup_analysis.png")
        print("  • efficiency_analysis.png")
        print("  • execution_time.png")
        print("  • scalability.png")
        print("\nInclude these in your report's 'Evaluation' section.")
        print("="*70 + "\n")
    else:
        print("\n✗ Failed to load benchmark data. Run 'make test-advanced' first.")

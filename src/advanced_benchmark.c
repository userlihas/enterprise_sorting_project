/**
 * ADVANCED BENCHMARKING SUITE FOR PARALLEL SORTING ALGORITHMS
 *
 * This program provides comprehensive performance evaluation:
 * - Execution time measurements
 * - Speedup analysis (parallel vs sequential)
 * - Efficiency metrics (useful work / total computational work)
 * - Scalability analysis (strong and weak scaling)
 * - Thread contention and synchronization overhead
 *
 * Compatible with Intel Core i7 9750H (6 cores, 12 threads)
 */

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include "utils.h"

// Forward declarations
void bubble_sort_sequential(int *arr, int n);
void merge_sort_sequential(int *arr, int n);
void bubble_sort_parallel(int *arr, int n, int threads);
void merge_sort_parallel(int *arr, int n, int threads);

// Data structure for storing comprehensive results
typedef struct
{
    char algorithm[50];
    int array_size;
    int thread_count;
    double execution_time;
    int verified;
    double speedup;      // T_seq / T_par
    double efficiency;   // Speedup / num_threads * 100%
    double overhead_pct; // Synchronization overhead
} BenchmarkResult;

// Statistics structure
typedef struct
{
    double mean;
    double std_dev;
    double min;
    double max;
} Statistics;

/**
 * Calculate basic statistics for multiple runs
 */
Statistics calculate_statistics(double *values, int count)
{
    Statistics stats = {0};
    double sum = 0, sum_sq = 0;

    stats.min = values[0];
    stats.max = values[0];

    for (int i = 0; i < count; i++)
    {
        sum += values[i];
        sum_sq += values[i] * values[i];
        if (values[i] < stats.min)
            stats.min = values[i];
        if (values[i] > stats.max)
            stats.max = values[i];
    }

    stats.mean = sum / count;
    double variance = (sum_sq / count) - (stats.mean * stats.mean);
    stats.std_dev = sqrt(variance >= 0 ? variance : 0);

    return stats;
}

/**
 * Run a single benchmark with multiple iterations for reliability
 */
double run_benchmark_with_iterations(
    void (*sort_func)(int *, int, int),
    int *original_arr, int n, int threads, int iterations,
    int *verified_out)
{
    double *times = (double *)malloc(iterations * sizeof(double));
    int *test_arr = (int *)malloc(n * sizeof(int));
    int all_verified = 1;

    for (int iter = 0; iter < iterations; iter++)
    {
        copy_array(original_arr, test_arr, n);

        double start = get_time_seconds();
        sort_func(test_arr, n, threads);
        times[iter] = get_time_seconds() - start;

        if (!verify_sorted(test_arr, n))
        {
            all_verified = 0;
        }
    }

    *verified_out = all_verified;

    // Use median instead of mean for robustness
    for (int i = 0; i < iterations - 1; i++)
    {
        for (int j = 0; j < iterations - i - 1; j++)
        {
            if (times[j] > times[j + 1])
            {
                double temp = times[j];
                times[j] = times[j + 1];
                times[j + 1] = temp;
            }
        }
    }

    double median = (iterations % 2 == 0)
                        ? (times[iterations / 2 - 1] + times[iterations / 2]) / 2.0
                        : times[iterations / 2];

    free(times);
    free(test_arr);

    return median;
}

/**
 * Wrapper for sequential algorithms (ignore thread count)
 */
void bubble_sort_seq_wrapper(int *arr, int n, int threads)
{
    (void)threads; // unused
    bubble_sort_sequential(arr, n);
}

void merge_sort_seq_wrapper(int *arr, int n, int threads)
{
    (void)threads; // unused
    merge_sort_sequential(arr, n);
}

/**
 * Print comprehensive results table
 */
void print_comprehensive_results(BenchmarkResult *results, int count)
{
    printf("\n");
    printf("╔═══════════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                    COMPREHENSIVE PERFORMANCE ANALYSIS                               ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ Algorithm           │ Array Size │ Threads │ Time (s) │ Speedup │ Efficiency │ Status ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════════════════════════╣\n");

    for (int i = 0; i < count; i++)
    {
        printf("║ %-18s │ %10d │ %7d │ %8.6f │ %7.2fx │ %10.2f%% │ %s ║\n",
               results[i].algorithm,
               results[i].array_size,
               results[i].thread_count,
               results[i].execution_time,
               results[i].speedup,
               results[i].efficiency,
               results[i].verified ? "✓" : "✗");
    }

    printf("╚═══════════════════════════════════════════════════════════════════════════════════════╝\n");
}

/**
 * Print speedup analysis for a specific array size
 */
void print_speedup_analysis(BenchmarkResult *results, int count, int array_size)
{
    printf("\n╔═══════════════════════════════════════════════════════════════╗\n");
    printf("║  SPEEDUP ANALYSIS - Array Size: %d                         ║\n", array_size);
    printf("╠═══════════════════════════════════════════════════════════════╣\n");
    printf("║ Algorithm      │ Threads │ Speedup │ Efficiency │ Scaling    ║\n");
    printf("╠═══════════════════════════════════════════════════════════════╣\n");

    for (int i = 0; i < count; i++)
    {
        if (results[i].array_size == array_size)
        {
            const char *scaling = "Linear";
            if (results[i].efficiency < 50)
                scaling = "Poor";
            else if (results[i].efficiency < 80)
                scaling = "Good";
            else if (results[i].efficiency > 90)
                scaling = "Excellent";

            printf("║ %-14s │ %7d │ %7.2fx │ %10.2f%% │ %-10s ║\n",
                   results[i].algorithm,
                   results[i].thread_count,
                   results[i].speedup,
                   results[i].efficiency,
                   scaling);
        }
    }

    printf("╚═══════════════════════════════════════════════════════════════╝\n");
}

/**
 * Main benchmark execution
 */
int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    printf("╔═══════════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                  ADVANCED PARALLEL SORTING BENCHMARK SUITE                          ║\n");
    printf("║              Evaluation: Sequential vs Multithreaded Algorithms                      ║\n");
    printf("║                 System: Intel Core i7 9750H (6 cores, 12 threads)                   ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════════════════════════╝\n\n");

    // Test configurations optimized for 6-core system
    int array_sizes[] = {10000, 50000, 100000, 500000, 1000000};
    int thread_configs[] = {1, 2, 4, 6, 8, 12}; // Up to 12 threads (hyperthreading)
    int num_sizes = 5;
    int num_thread_configs = 6;
    int iterations_per_test = 3; // Multiple runs for reliability

    // Storage for results
    int total_results = num_sizes * num_thread_configs * 4; // 4 algorithms
    BenchmarkResult *all_results = (BenchmarkResult *)malloc(total_results * sizeof(BenchmarkResult));
    int result_count = 0;

    // Run benchmarks
    for (int s = 0; s < num_sizes; s++)
    {
        int n = array_sizes[s];

        printf("\n╔════════════════════════════════════════════════════════════════╗\n");
        printf("║  TESTING ARRAY SIZE: %d elements (%.2f MB)              ║\n",
               n, (double)(n * sizeof(int)) / (1024 * 1024));
        printf("╚════════════════════════════════════════════════════════════════╝\n");

        // Generate test data once
        int *original = (int *)malloc(n * sizeof(int));
        generate_random_array(original, n, n * 10);

        // Get sequential baseline for bubble sort
        printf("\n[1/4] Bubble Sort Sequential (Baseline)...");
        fflush(stdout);
        int verified_bs;
        double bubble_seq_time = run_benchmark_with_iterations(
            bubble_sort_seq_wrapper, original, n, 1, iterations_per_test, &verified_bs);
        printf(" %.6f seconds\n", bubble_seq_time);

        // Get sequential baseline for merge sort
        printf("[2/4] Merge Sort Sequential (Baseline)...");
        fflush(stdout);
        int verified_ms;
        double merge_seq_time = run_benchmark_with_iterations(
            merge_sort_seq_wrapper, original, n, 1, iterations_per_test, &verified_ms);
        printf(" %.6f seconds\n", merge_seq_time);

        // Test parallel algorithms with different thread counts
        for (int t = 0; t < num_thread_configs; t++)
        {
            int num_threads = thread_configs[t];

            if (num_threads > 1)
            { // Skip duplicate thread=1 tests
                printf("\n[3/4] Bubble Sort Parallel (%d threads)...", num_threads);
                fflush(stdout);
                int verified_par;
                double bubble_par_time = run_benchmark_with_iterations(
                    bubble_sort_parallel, original, n, num_threads, iterations_per_test, &verified_par);
                printf(" %.6f seconds\n", bubble_par_time);

                // Store result
                BenchmarkResult *res = &all_results[result_count++];
                snprintf(res->algorithm, 50, "Bubble Sort");
                res->array_size = n;
                res->thread_count = num_threads;
                res->execution_time = bubble_par_time;
                res->verified = verified_par;
                res->speedup = bubble_seq_time / bubble_par_time;
                res->efficiency = (res->speedup / num_threads) * 100.0;
                res->overhead_pct = ((bubble_seq_time * num_threads - bubble_par_time) / (bubble_seq_time * num_threads)) * 100.0;
            }
            else
            {
                // Store sequential result
                BenchmarkResult *res = &all_results[result_count++];
                snprintf(res->algorithm, 50, "Bubble Sort");
                res->array_size = n;
                res->thread_count = 1;
                res->execution_time = bubble_seq_time;
                res->verified = verified_bs;
                res->speedup = 1.0;
                res->efficiency = 100.0;
                res->overhead_pct = 0.0;
            }

            if (num_threads > 1)
            { // Skip duplicate thread=1 tests
                printf("[4/4] Merge Sort Parallel (%d threads)...", num_threads);
                fflush(stdout);
                int verified_par;
                double merge_par_time = run_benchmark_with_iterations(
                    merge_sort_parallel, original, n, num_threads, iterations_per_test, &verified_par);
                printf(" %.6f seconds\n", merge_par_time);

                // Store result
                BenchmarkResult *res = &all_results[result_count++];
                snprintf(res->algorithm, 50, "Merge Sort");
                res->array_size = n;
                res->thread_count = num_threads;
                res->execution_time = merge_par_time;
                res->verified = verified_par;
                res->speedup = merge_seq_time / merge_par_time;
                res->efficiency = (res->speedup / num_threads) * 100.0;
                res->overhead_pct = ((merge_seq_time * num_threads - merge_par_time) / (merge_seq_time * num_threads)) * 100.0;
            }
            else
            {
                // Store sequential result
                BenchmarkResult *res = &all_results[result_count++];
                snprintf(res->algorithm, 50, "Merge Sort");
                res->array_size = n;
                res->thread_count = 1;
                res->execution_time = merge_seq_time;
                res->verified = verified_ms;
                res->speedup = 1.0;
                res->efficiency = 100.0;
                res->overhead_pct = 0.0;
            }
        }

        free(original);
    }

    // Print comprehensive results
    printf("\n\n");
    print_comprehensive_results(all_results, result_count);

    // Print speedup analysis for each array size
    for (int s = 0; s < num_sizes; s++)
    {
        print_speedup_analysis(all_results, result_count, array_sizes[s]);
    }

    // Save results to CSV for graph generation
    FILE *csv = fopen("benchmark_results.csv", "w");
    if (csv)
    {
        fprintf(csv, "Algorithm,ArraySize,ThreadCount,ExecutionTime,Speedup,Efficiency,Verified\n");
        for (int i = 0; i < result_count; i++)
        {
            fprintf(csv, "%s,%d,%d,%.6f,%.2f,%.2f,%d\n",
                    all_results[i].algorithm,
                    all_results[i].array_size,
                    all_results[i].thread_count,
                    all_results[i].execution_time,
                    all_results[i].speedup,
                    all_results[i].efficiency,
                    all_results[i].verified);
        }
        fclose(csv);
        printf("\n✓ Results saved to benchmark_results.csv\n");
    }

    free(all_results);

    printf("\n╔═══════════════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                           BENCHMARK COMPLETE                                       ║\n");
    printf("║                   Check benchmark_results.csv for detailed data                    ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════════════════════════╝\n");

    return 0;
}

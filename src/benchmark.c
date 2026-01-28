/**
 * this program runs all four sorting algorithms with various configurations
 * and generates performance comparison data
 */

#include <pthread.h>
#include "utils.h"

// forward declarations from other files
void bubble_sort_sequential(int *arr, int n);
void merge_sort_sequential(int *arr, int n);
void bubble_sort_parallel(int *arr, int n, int threads);
void merge_sort_parallel(int *arr, int n, int threads);

/**
 * runs benchmark for a specific algorithm
 */
typedef struct
{
    char *name;
    double execution_time;
    int verified;
    double speedup;
    double efficiency;
} BenchmarkResult;

/**
 * prints results in table format
 */
void print_results_table(BenchmarkResult *results, int count, int n, int threads)
{
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════════╗\n");
    printf("║           BENCHMARK RESULTS - Array Size: %-8d             ║\n", n);
    printf("║                    Thread Count: %-2d                            ║\n", threads);
    printf("╠════════════════════════════════════════════════════════════════════╣\n");
    printf("║ Algorithm          │ Time (s)  │ Speedup │ Efficiency │ Status  ║\n");
    printf("╠════════════════════════════════════════════════════════════════════╣\n");

    for (int i = 0; i < count; i++)
    {
        printf("║ %-18s │ %9.6f │ %7.2fx │   %6.2f%% │ %s ║\n",
        results[i].name,
        results[i].execution_time,
        results[i].speedup,
        results[i].efficiency,
        results[i].verified ? "✓ PASS" : "✗ FAIL");
    }

    printf("╚════════════════════════════════════════════════════════════════════╝\n");
}

/**
 * main benchmark function
 */
int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;
    // test configurations
    int sizes[] = {10000, 50000, 100000};
    int thread_counts[] = {1, 2, 4, 8};
    int num_sizes = 3;
    int num_thread_configs = 4;

    printf("╔════════════════════════════════════════════════════════════════════╗\n");
    printf("║                       SORTING BENCHMARK SUITE                     ║\n");
    printf("║         Sequential vs Parallel Sorting Algorithm Analysis         ║\n");
    printf("╚════════════════════════════════════════════════════════════════════╝\n\n");

    // run benchmarks for each size
    for (int s = 0; s < num_sizes; s++)
    {
        int n = sizes[s];

        printf("\n═══════════════════════════════════════════════════════════════════\n");
        printf("  TESTING WITH ARRAY SIZE: %d elements\n", n);
        printf("═══════════════════════════════════════════════════════════════════\n");

        // allocate arrays
        int *original = (int *)malloc(n * sizeof(int));
        int *test_arr = (int *)malloc(n * sizeof(int));

        // generate random data once
        generate_random_array(original, n, n * 10);

        // test sequential algorithms first (baseline)
        BenchmarkResult seq_results[2];

        // sequential Bubble Sort
        printf("\n[1/2] Testing Sequential Bubble Sort...\n");
        copy_array(original, test_arr, n);
        double start = get_time_seconds();
        bubble_sort_sequential(test_arr, n);
        double bubble_seq_time = get_time_seconds() - start;

        seq_results[0].name = "Bubble (Sequential)";
        seq_results[0].execution_time = bubble_seq_time;
        seq_results[0].verified = verify_sorted(test_arr, n);
        seq_results[0].speedup = 1.0;
        seq_results[0].efficiency = 100.0;

        printf("    Completed in %.6f seconds\n", bubble_seq_time);

        // sequential merge sort
        printf("[2/2] Testing Sequential Merge Sort...\n");
        copy_array(original, test_arr, n);
        start = get_time_seconds();
        merge_sort_sequential(test_arr, n);
        double merge_seq_time = get_time_seconds() - start;

        seq_results[1].name = "Merge (Sequential)";
        seq_results[1].execution_time = merge_seq_time;
        seq_results[1].verified = verify_sorted(test_arr, n);
        seq_results[1].speedup = 1.0;
        seq_results[1].efficiency = 100.0;

        printf("    Completed in %.6f seconds\n", merge_seq_time);

        // print sequential results
        print_results_table(seq_results, 2, n, 1);

        // test parallel algorithms with different thread counts
        for (int t = 1; t < num_thread_configs; t++)
        {
            int threads = thread_counts[t];

            printf("\n--- Testing with %d threads ---\n", threads);

            BenchmarkResult par_results[2];

            // parallel bubble sort
            printf("[1/2] Testing Parallel Bubble Sort...\n");
            copy_array(original, test_arr, n);
            start = get_time_seconds();
            bubble_sort_parallel(test_arr, n, threads);
            double bubble_par_time = get_time_seconds() - start;

            par_results[0].name = "Bubble (Parallel)";
            par_results[0].execution_time = bubble_par_time;
            par_results[0].verified = verify_sorted(test_arr, n);
            par_results[0].speedup = bubble_seq_time / bubble_par_time;
            par_results[0].efficiency = (par_results[0].speedup / threads) * 100.0;

            printf("    Completed in %.6f seconds (Speedup: %.2fx)\n",
                bubble_par_time, par_results[0].speedup);

            // parallel merge sort
            printf("[2/2] Testing Parallel Merge Sort...\n");
            copy_array(original, test_arr, n);
            start = get_time_seconds();
            merge_sort_parallel(test_arr, n, threads);
            double merge_par_time = get_time_seconds() - start;

            par_results[1].name = "Merge (Parallel)";
            par_results[1].execution_time = merge_par_time;
            par_results[1].verified = verify_sorted(test_arr, n);
            par_results[1].speedup = merge_seq_time / merge_par_time;
            par_results[1].efficiency = (par_results[1].speedup / threads) * 100.0;

            printf("    Completed in %.6f seconds (Speedup: %.2fx)\n",
                merge_par_time, par_results[1].speedup);

            // print parallel results
            print_results_table(par_results, 2, n, threads);
        }

        // cleanup
        free(original);
        free(test_arr);
    }

    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════════╗\n");
    printf("║                    BENCHMARK COMPLETED                             ║\n");
    printf("║  Results can be used for performance analysis and report graphs    ║\n");
    printf("╚════════════════════════════════════════════════════════════════════╝\n\n");

    return 0;
}
// parallel bubble sort using odd-even transposition
// took forever to debug but finally works!

#include <pthread.h>
#include <stdint.h>
#include "utils.h"

// need globals because threads cant share local variables easily
int *global_array;          // the array we're sorting
int array_size;             // how many elements
int num_threads;            // how many threads to use
volatile int global_sorted; // flag to check if done (volatile for thread safety)
pthread_barrier_t barrier;  // makes threads wait for each other

// simple swap function
static void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

// each thread runs this function
// odd-even transposition: threads compare different pairs in odd/even phases
void *odd_even_sort_worker(void *arg)
{
    uintptr_t tid = (uintptr_t)arg; // thread ID
    int iterations = 0;
    int max_iterations = array_size; // prevent infinite loop

    while (iterations < max_iterations)
    {
        int local_sorted = 1; // assume sorted until we find a swap

        // odd phase: compare pairs at odd indices (1-2, 3-4, 5-6, etc.)
        // each thread handles different pairs based on its ID
        for (int i = 1 + (int)tid * 2; i < array_size - 1; i += num_threads * 2)
        {
            if (global_array[i] > global_array[i + 1])
            {
                swap(&global_array[i], &global_array[i + 1]);
                local_sorted = 0; // found something to swap
            }
        }

        // wait for everyone to finish odd phase
        pthread_barrier_wait(&barrier);

        // even phase: compare pairs at even indices (0-1, 2-3, 4-5, etc.)
        for (int i = 0 + (int)tid * 2; i < array_size - 1; i += num_threads * 2)
        {
            if (global_array[i] > global_array[i + 1])
            {
                swap(&global_array[i], &global_array[i + 1]);
                local_sorted = 0;
            }
        }

        // wait for everyone to finish even phase
        pthread_barrier_wait(&barrier);

        // only thread 0 resets the sorted flag
        if (tid == 0)
        {
            global_sorted = 1;
        }

        pthread_barrier_wait(&barrier);

        // if this thread made any swaps, mark as not sorted
        if (local_sorted == 0)
        {
            global_sorted = 0;
        }

        pthread_barrier_wait(&barrier);

        // if array is sorted, we're done
        if (global_sorted == 1)
        {
            break;
        }

        iterations++;
    }

    return NULL;
}

/**
 * parallel bubble sort using odd-even transposition
 *
 * @param arr: Array to sort
 * @param n: Array size
 * @param threads: Number of threads to use
 */
void bubble_sort_parallel(int *arr, int n, int threads)
{
    global_array = arr;
    array_size = n;
    num_threads = threads;
    global_sorted = 0;

    // initialize barrier for thread synchronization (4 barriers per iteration)
    pthread_barrier_init(&barrier, NULL, threads);

    // create threads
    pthread_t *thread_ids = (pthread_t *)malloc(threads * sizeof(pthread_t));

    for (long i = 0; i < threads; i++)
    {
        pthread_create(&thread_ids[i], NULL, odd_even_sort_worker, (void *)(uintptr_t)i);
    }

    // wait for all threads to complete
    for (int i = 0; i < threads; i++)
    {
        pthread_join(thread_ids[i], NULL);
    }

    // cleanup
    pthread_barrier_destroy(&barrier);
    free(thread_ids);
}

/**
 * main function for testing and benchmarking
 */
#ifndef SORT_LIB_ONLY
int main(int argc, char *argv[])
{
    // default parameters
    int n = 10000;
    int threads = 4;

    // parse command line arguments
    if (argc > 1)
        n = atoi(argv[1]);
    if (argc > 2)
        threads = atoi(argv[2]);

    printf("=== Parallel Bubble Sort (Odd-Even Transposition) ===\n");
    printf("Array size: %d\n", n);
    printf("Number of threads: %d\n\n", threads);

    // allocate memory
    int *arr = (int *)malloc(n * sizeof(int));
    if (arr == NULL)
    {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    // generate random array
    generate_random_array(arr, n, n * 10);

    printf("Before sorting (first 10): ");
    print_array(arr, n, 10);

    // perform parallel sorting
    printf("\nSorting with %d threads...\n", threads);
    double start_time = get_time_seconds();
    bubble_sort_parallel(arr, n, threads);
    double end_time = get_time_seconds();
    double elapsed = end_time - start_time;

    printf("After sorting (first 10): ");
    print_array(arr, n, 10);

    // verify correctness
    if (verify_sorted(arr, n))
    {
        printf("\n✓ Array is correctly sorted\n");
    }
    else
    {
        printf("\n✗ Sorting failed\n");
    }

    // print performance metrics
    printf("\n--- Performance Metrics ---\n");
    printf("Execution Time: %.6f seconds\n", elapsed);
    printf("Elements per second: %.2f\n", n / elapsed);
    printf("Threads used: %d\n", threads);

    // cleanup
    free(arr);

    return 0;
}
#endif
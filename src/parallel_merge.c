// parallel merge sort split array into chunks, each thread sorts its chunk
// then merge all sorted chunks back together

#include <pthread.h>
#include "utils.h"

// data to pass to each thread
typedef struct
{
    int *arr;      // the array
    int left;      // start index for this thread
    int right;     // end index for this thread
    int thread_id; // which thread this is
} ThreadData;

// merge function - same as sequential version
static void merge(int *arr, int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2)
    {
        if (L[i] <= R[j])
        {
            arr[k++] = L[i++];
        }
        else
        {
            arr[k++] = R[j++];
        }
    }

    while (i < n1)
        arr[k++] = L[i++];
    while (j < n2)
        arr[k++] = R[j++];

    free(L);
    free(R);
}

// standard recursive merge sort
static void merge_sort_recursive(int *arr, int left, int right)
{
    if (left < right)
    {
        int mid = left + (right - left) / 2;
        merge_sort_recursive(arr, left, mid);
        merge_sort_recursive(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

// function each thread runs
void *merge_sort_thread(void *arg)
{
    ThreadData *data = (ThreadData *)arg;

    // sort my chunk of the array
    merge_sort_recursive(data->arr, data->left, data->right);

    return NULL;
}

// main parallel merge sort function
void merge_sort_parallel(int *arr, int n, int num_threads)
{
    // sanity checks
    if (num_threads > n)
        num_threads = n;
    if (num_threads < 1)
        num_threads = 1;

    pthread_t *threads = (pthread_t *)malloc(num_threads * sizeof(pthread_t));
    ThreadData *thread_data = (ThreadData *)malloc(num_threads * sizeof(ThreadData));

    int chunk_size = n / num_threads;

    // phase 1: each thread sorts its chunk in parallel
    for (int i = 0; i < num_threads; i++)
    {
        thread_data[i].arr = arr;
        thread_data[i].left = i * chunk_size;

        // last thread gets any leftover elements
        if (i == num_threads - 1)
        {
            thread_data[i].right = n - 1;
        }
        else
        {
            thread_data[i].right = (i + 1) * chunk_size - 1;
        }

        thread_data[i].thread_id = i;

        pthread_create(&threads[i], NULL, merge_sort_thread, &thread_data[i]);
    }

    // wait for all threads to finish
    for (int i = 0; i < num_threads; i++)
    {
        pthread_join(threads[i], NULL);
    }

    // phase 2: merge all the sorted chunks together
    int current_chunk_size = chunk_size;

    while (current_chunk_size < n)
    {
        for (int i = 0; i < n; i += 2 * current_chunk_size)
        {
            int left = i;
            int mid = i + current_chunk_size - 1;
            int right = (i + 2 * current_chunk_size - 1 < n - 1) ? i + 2 * current_chunk_size - 1 : n - 1;

            if (mid < right)
            {
                merge(arr, left, mid, right);
            }
        }
        current_chunk_size *= 2;
    }

    // cleanup
    free(threads);
    free(thread_data);
}

/**
 * main function for testing and benchmarking
 */
#ifndef SORT_LIB_ONLY
int main(int argc, char *argv[])
{
    // default parameters
    int n = 100000;
    int threads = 4;

    // parse command line arguments
    if (argc > 1)
        n = atoi(argv[1]);
    if (argc > 2)
        threads = atoi(argv[2]);

    printf("=== Parallel Merge Sort ===\n");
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
    merge_sort_parallel(arr, n, threads);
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
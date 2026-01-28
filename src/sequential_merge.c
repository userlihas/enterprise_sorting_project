// merge sort much faster than bubble sort
// O(n log n):time instead of O(n²):space

#include "utils.h"

// merge two sorted halves into one sorted array
static void merge(int *arr, int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    // need temp arrays to hold both halves
    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));

    // copy data to temp arrays
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    // merge back into main array
    int i = 0, j = 0, k = left;

    // pick smaller element from left or right
    while (i < n1 && j < n2)
    {
        if (L[i] <= R[j])
        {
            arr[k] = L[i];
            i++;
        }
        else
        {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    // copy any leftover elements
    while (i < n1)
    {
        arr[k] = L[i];
        i++;
        k++;
    }

    while (j < n2)
    {
        arr[k] = R[j];
        j++;
        k++;
    }

    free(L);
    free(R);
}

// recursive merge sort - divide and conquer
static void merge_sort_recursive(int *arr, int left, int right)
{
    if (left < right)
    {
        int mid = left + (right - left) / 2;

        // sort left half
        merge_sort_recursive(arr, left, mid);

        // sort right half
        merge_sort_recursive(arr, mid + 1, right);

        // merge both sorted halves
        merge(arr, left, mid, right);
    }
}

/**
 * wrapper function for merge sort
 *
 * @param arr: array to sort
 * @param n: array size
 */
void merge_sort_sequential(int *arr, int n)
{
    merge_sort_recursive(arr, 0, n - 1);
}

/**
 * main function for testing and benchmarking
 */
#ifndef SORT_LIB_ONLY
int main(int argc, char *argv[])
{
    // default parameters
    int n = 100000;

    // parse command line arguments
    if (argc > 1)
    {
        n = atoi(argv[1]);
    }

    printf("=== Sequential Merge Sort ===\n");
    printf("Array size: %d\n\n", n);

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

    // perform sorting and measure time
    printf("\nSorting...\n");
    double start_time = get_time_seconds();
    merge_sort_sequential(arr, n);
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

    // cleanup
    free(arr);

    return 0;
}
#endif
// time Complexity: O(n²)
// space Complexity: O(1)
// compares neighbors and swaps if needed

#include "utils.h"

// swap helper
static void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

// standard bubble sort algorithm
void bubble_sort_sequential(int *arr, int n)
{
    int i, j;
    int swapped;

    // keep going through array until sorted
    for (i = 0; i < n - 1; i++)
    {
        swapped = 0;

        // compare each pair of neighbors
        for (j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                swap(&arr[j], &arr[j + 1]);
                swapped = 1;
            }
        }

        // if nothing swapped then we are done early
        if (swapped == 0)
        {
            break;
        }
    }
}

/**
 * main function for testing and benchmarking
 */
#ifndef SORT_LIB_ONLY
int main(int argc, char *argv[])
{
    // default parameters
    int n = 10000;

    // parse command line arguments
    if (argc > 1)
    {
        n = atoi(argv[1]);
    }

    printf("=== Sequential Bubble Sort ===\n");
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
    bubble_sort_sequential(arr, n);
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
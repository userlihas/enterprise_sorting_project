// utility functions used by all sorting programs

#include "utils.h"

// fill array with random numbers for testing
void generate_random_array(int *arr, int n, int max_value)
{
    srand(time(NULL));
    for (int i = 0; i < n; i++)
    {
        arr[i] = rand() % max_value;
    }
}

// copy array - useful for running multiple tests on same data
void copy_array(int *source, int *dest, int n)
{
    for (int i = 0; i < n; i++)
    {
        dest[i] = source[i];
    }
}

// check if array is actually sorted (catches bugs)
int verify_sorted(int *arr, int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        if (arr[i] > arr[i + 1])
        {
            printf("Sort verification failed at index %d: %d > %d\n", i, arr[i], arr[i + 1]);
            return 0;
        }
    }
    return 1;
}

// print array (limit output so we dont flood console)
void print_array(int *arr, int n, int limit)
{
    int print_count = (n < limit) ? n : limit;
    printf("[");
    for (int i = 0; i < print_count; i++)
    {
        printf("%d", arr[i]);
        if (i < print_count - 1)
            printf(", ");
    }
    if (n > limit)
        printf("...");
    printf("]\n");
}

// get current time for benchmarking
double get_time_seconds()
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec + tv.tv_usec / 1000000.0;
}
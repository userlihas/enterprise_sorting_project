// Minimal benchmark main to test build
#include <stdio.h>
#include <stdlib.h>
#include "utils.h"

// Forward declaration from sequential_bubble.c
void bubble_sort(int *arr, int n);

int main(int argc, char **argv)
{
    int n = 10000;
    int maxv = 100000;
    if (argc > 1)
        n = atoi(argv[1]);
    if (n <= 0)
        n = 10000;

    int *arr = (int *)malloc(sizeof(int) * n);
    if (!arr)
    {
        fprintf(stderr, "Allocation failed\n");
        return 1;
    }

    generate_random_array(arr, n, maxv);

    double t0 = get_time_seconds();
    bubble_sort(arr, n);
    double t1 = get_time_seconds();

    int ok = verify_sorted(arr, n);
    printf("Bubble sort n=%d time=%.6f s sorted=%s\n", n, (t1 - t0), ok ? "yes" : "no");

    // Uncomment to see a small sample
    // print_array(arr, n, 20);

    free(arr);
    return ok ? 0 : 2;
}

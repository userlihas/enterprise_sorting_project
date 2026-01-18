// Minimal utility implementations for sorting project
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#endif

void generate_random_array(int *arr, int n, int max_value)
{
    srand((unsigned)time(NULL));
    for (int i = 0; i < n; ++i)
    {
        arr[i] = rand() % (max_value > 0 ? max_value : 1);
    }
}

void copy_array(int *source, int *dest, int n)
{
    for (int i = 0; i < n; ++i)
    {
        dest[i] = source[i];
    }
}

int verify_sorted(int *arr, int n)
{
    for (int i = 1; i < n; ++i)
    {
        if (arr[i - 1] > arr[i])
            return 0;
    }
    return 1;
}

void print_array(int *arr, int n, int limit)
{
    int count = (limit > 0 && limit < n) ? limit : n;
    for (int i = 0; i < count; ++i)
    {
        printf("%d ", arr[i]);
    }
    if (count < n)
        printf("... (%d total)\n", n);
    else
        printf("\n");
}

double get_time_seconds()
{
#ifdef _WIN32
    static LARGE_INTEGER freq = {0};
    if (freq.QuadPart == 0)
    {
        QueryPerformanceFrequency(&freq);
    }
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return (double)counter.QuadPart / (double)freq.QuadPart;
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec / 1e9;
#endif
}

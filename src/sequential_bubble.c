// Basic bubble sort implementation
#include <stddef.h>

void bubble_sort(int *arr, int n)
{
    if (!arr || n <= 1)
        return;
    for (int i = 0; i < n - 1; ++i)
    {
        int swapped = 0;
        for (int j = 0; j < n - 1 - i; ++j)
        {
            if (arr[j] > arr[j + 1])
            {
                int tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
                swapped = 1;
            }
        }
        if (!swapped)
            break;
    }
}

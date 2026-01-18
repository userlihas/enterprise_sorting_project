#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>

// Function prototypes
void generate_random_array(int *arr, int n, int max_value);
void copy_array(int *source, int *dest, int n);
int verify_sorted(int *arr, int n);
void print_array(int *arr, int n, int limit);
double get_time_seconds();

#endif // UTILS_H
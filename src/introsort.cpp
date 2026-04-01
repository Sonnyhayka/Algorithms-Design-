#include "sorting_algorithms.h"
#include <cmath>

void introsort_util(std::vector<int>& arr, int low, int high, int max_depth) {
    int size = high - low + 1;
    if (size <= 16) {
        insertion_sort(arr, low, high);
        return;
    }
    // If the recursion depth limit is reached, use heap sort
    if (max_depth == 0) {
        heap_sort(arr, low, high);
        return;
    }
    // Partition the array and recursively sort the partitions
    int pi = partition(arr, low, high);
    introsort_util(arr, low, pi - 1, max_depth - 1);
    introsort_util(arr, pi + 1, high, max_depth - 1);
}
// Main introsort function
void introsort(std::vector<int>& arr, int low, int high) {
    int n = high - low + 1;
    // Calculate the maximum depth for recursion (2 * log2(n))
    int max_depth = 2 * static_cast<int>(std::log2(n));
    introsort_util(arr, low, high, max_depth);
}


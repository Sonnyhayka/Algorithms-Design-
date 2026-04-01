#include "sorting_algorithms.h"
#include <algorithm>
// Standard partition function for quicksort
int partition(std::vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        // If the current element is smaller than or equal to the pivot, swap it with the element at index i
        if (arr[j] <= pivot) {
            i++;
            std::swap(arr[i], arr[j]);
        }
    }
    // Place the pivot in its correct position
    std::swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quicksort(std::vector<int>& arr, int low, int high, int max_depth) {
    if (low < high) {
        // If the recursion depth limit is reached, use heap sort
        if (max_depth == 0) {
            heap_sort(arr, low, high);
            return;
        }
        // Partition the array and recursively sort the partitions
        int pi = partition(arr, low, high);
        quicksort(arr, low, pi - 1, max_depth - 1);
        quicksort(arr, pi + 1, high, max_depth - 1);
    }
}

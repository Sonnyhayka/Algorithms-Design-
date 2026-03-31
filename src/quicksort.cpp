#include "sorting_algorithms.h"
#include <algorithm>

int partition(std::vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            std::swap(arr[i], arr[j]);
        }
    }
    std::swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quicksort(std::vector<int>& arr, int low, int high, int max_depth) {
    if (low < high) {
        if (max_depth == 0) {
            heap_sort(arr, low, high);
            return;
        }
        int pi = partition(arr, low, high);
        quicksort(arr, low, pi - 1, max_depth - 1);
        quicksort(arr, pi + 1, high, max_depth - 1);
    }
}

#include "sorting_algorithms.h"

void insertion_sort(std::vector<int>& arr, int low, int high) {
    // Standard insertion sort implementation
    for (int i = low + 1; i <= high; i++) {
        int key = arr[i];
        int j = i - 1;
        // Move elements of arr[low..i-1], that are greater than key, to one position ahead
        while (j >= low && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

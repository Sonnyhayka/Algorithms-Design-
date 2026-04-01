#include "sorting_algorithms.h"
#include <algorithm>
// Standard heap sort implementation
void heapify(std::vector<int>& arr, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    if (left < n && arr[left] > arr[largest])
        largest = left;
    if (right < n && arr[right] > arr[largest])
        largest = right;
    if (largest != i) {
        std::swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

void heap_sort(std::vector<int>& arr, int low, int high) {
    int n = high - low + 1;
    // Create a temporary array to hold the elements to be sorted
    std::vector<int> temp(arr.begin() + low, arr.begin() + high + 1);
    
    // Build heap (rearrange array)
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(temp, n, i);
    
        // One by one extract elements from heap
    for (int i = n - 1; i > 0; i--) {
        // Move current root to end
        std::swap(temp[0], temp[i]);
        heapify(temp, i, 0);
    }
    // Copy sorted elements back to original array
    for (int i = 0; i < n; i++)
        arr[low + i] = temp[i];
}
// Heap sort implementation using MemoryPool for temporary storage
void heap_sort(std::vector<int>& arr, int low, int high, MemoryPool& pool) {
    int n = high - low + 1;
    int* temp = static_cast<int*>(pool.allocate(n * sizeof(int)));
    for (int i = 0; i < n; i++)
        temp[i] = arr[low + i];
    std::vector<int> temp_vec(temp, temp + n);
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(temp_vec, n, i);
    for (int i = n - 1; i > 0; i--) {
        std::swap(temp_vec[0], temp_vec[i]);
        heapify(temp_vec, i, 0);
    }
    for (int i = 0; i < n; i++)
        arr[low + i] = temp_vec[i];
    pool.deallocate(temp);
}

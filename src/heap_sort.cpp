#include "sorting_algorithms.h"
#include <utility>

namespace {

void heapify(int* data, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    if (left < n && data[left] > data[largest])
        largest = left;
    if (right < n && data[right] > data[largest])
        largest = right;
    if (largest != i) {
        std::swap(data[i], data[largest]);
        heapify(data, n, largest);
    }
}

void heap_sort_buffer(int* data, int n) {
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(data, n, i);
    for (int i = n - 1; i > 0; i--) {
        std::swap(data[0], data[i]);
        heapify(data, i, 0);
    }
}

}

void heap_sort(std::vector<int>& arr, int low, int high) {
    heap_sort_buffer(arr.data() + low, high - low + 1);
}

void heap_sort(std::vector<int>& arr, int low, int high, MemoryPool& pool) {
    int n = high - low + 1;
    if (n <= 1) return;
    int* temp = static_cast<int*>(pool.allocate(n * sizeof(int)));
    for (int i = 0; i < n; i++)
        temp[i] = arr[low + i];
    heap_sort_buffer(temp, n);
    for (int i = 0; i < n; i++)
        arr[low + i] = temp[i];
    pool.deallocate(temp);
}

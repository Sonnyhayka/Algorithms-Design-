#include "sorting_algorithms.h"
#include <cmath>

namespace {

void introsort_util(std::vector<int>& arr, int low, int high, int max_depth) {
    int size = high - low + 1;
    if (size <= 16) {
        insertion_sort(arr, low, high);
        return;
    }
    if (max_depth == 0) {
        heap_sort(arr, low, high);
        return;
    }
    int pi = partition(arr, low, high);
    introsort_util(arr, low, pi - 1, max_depth - 1);
    introsort_util(arr, pi + 1, high, max_depth - 1);
}

}

void introsort(std::vector<int>& arr, int low, int high) {
    int n = high - low + 1;
    if (n <= 1) return;
    int max_depth = 2 * static_cast<int>(std::log2(n));
    introsort_util(arr, low, high, max_depth);
}


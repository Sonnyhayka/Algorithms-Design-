#ifndef SORTING_ALGORITHMS_H
#define SORTING_ALGORITHMS_H

#include <vector>
#include "memory_pool.h"

void insertion_sort(std::vector<int>& arr, int low, int high);
int partition(std::vector<int>& arr, int low, int high);
void quicksort(std::vector<int>& arr, int low, int high, int max_depth);
void heap_sort(std::vector<int>& arr, int low, int high);
void heap_sort(std::vector<int>& arr, int low, int high, MemoryPool& pool);
void introsort(std::vector<int>& arr, int low, int high);

#endif

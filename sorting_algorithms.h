#ifndef SORTING_ALGORITHMS_H
#define SORTING_ALGORITHMS_H

 

#include <vector>

 

// Function prototypes for sorting algorithms

 

// Insertion Sort for small arrays
void insertion_sort(std::vector<int>& arr, int low, int high);

 

// Partition function for QuickSort
int partition(std::vector<int>& arr, int low, int high);

// QuickSort function
void quicksort(std::vector<int>& arr, int low, int high, int max_depth);

 

// Heapify function for HeapSort
void heapify(std::vector<int>& arr, int n, int i);

 

// HeapSort function
void heap_sort(std::vector<int>& arr, int low, int high);

 

// Introsort function
void introsort(std::vector<int>& arr, int low, int high);

 

// Introsort utility to handle depth switching
void introsort_util(std::vector<int>& arr, int low, int high, int max_depth);

 

#endif // SORTING_ALGORITHMS_H
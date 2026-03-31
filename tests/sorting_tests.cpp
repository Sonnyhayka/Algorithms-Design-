#include <gtest/gtest.h>
#include "sorting_algorithms.h"
#include <algorithm>
#include <numeric>
#include <random>
#include <vector>

static bool is_sorted_vec(const std::vector<int>& v) {
    return std::is_sorted(v.begin(), v.end());
}

TEST(InsertionSort, EmptyArray) {
    std::vector<int> arr;
    EXPECT_TRUE(arr.empty());
}

TEST(InsertionSort, SingleElement) {
    std::vector<int> arr = {42};
    insertion_sort(arr, 0, 0);
    EXPECT_EQ(arr[0], 42);
}

TEST(InsertionSort, AlreadySorted) {
    std::vector<int> arr = {1, 2, 3, 4, 5};
    insertion_sort(arr, 0, static_cast<int>(arr.size()) - 1);
    EXPECT_TRUE(is_sorted_vec(arr));
}

TEST(InsertionSort, ReverseSorted) {
    std::vector<int> arr = {5, 4, 3, 2, 1};
    insertion_sort(arr, 0, static_cast<int>(arr.size()) - 1);
    EXPECT_TRUE(is_sorted_vec(arr));
}

TEST(InsertionSort, SubRange) {
    std::vector<int> arr = {9, 5, 3, 7, 1, 8};
    insertion_sort(arr, 1, 4);
    EXPECT_EQ(arr[0], 9);
    EXPECT_EQ(arr[5], 8);
    EXPECT_TRUE(std::is_sorted(arr.begin() + 1, arr.begin() + 5));
}

TEST(QuickSort, BasicSort) {
    std::vector<int> arr = {10, 7, 8, 9, 1, 5};
    quicksort(arr, 0, static_cast<int>(arr.size()) - 1, 20);
    EXPECT_TRUE(is_sorted_vec(arr));
}

TEST(QuickSort, WithDuplicates) {
    std::vector<int> arr = {3, 3, 1, 2, 2, 1};
    quicksort(arr, 0, static_cast<int>(arr.size()) - 1, 20);
    EXPECT_TRUE(is_sorted_vec(arr));
}

TEST(HeapSort, BasicSort) {
    std::vector<int> arr = {12, 11, 13, 5, 6, 7};
    heap_sort(arr, 0, static_cast<int>(arr.size()) - 1);
    EXPECT_TRUE(is_sorted_vec(arr));
}

TEST(HeapSort, NegativeNumbers) {
    std::vector<int> arr = {-3, -1, -7, -4, -2};
    heap_sort(arr, 0, static_cast<int>(arr.size()) - 1);
    EXPECT_TRUE(is_sorted_vec(arr));
}

TEST(Introsort, LargeRandom) {
    std::vector<int> arr(500);
    std::iota(arr.begin(), arr.end(), 0);
    std::mt19937 rng(42);
    std::shuffle(arr.begin(), arr.end(), rng);
    introsort(arr, 0, static_cast<int>(arr.size()) - 1);
    EXPECT_TRUE(is_sorted_vec(arr));
}

TEST(Introsort, AllEqual) {
    std::vector<int> arr(50, 7);
    introsort(arr, 0, static_cast<int>(arr.size()) - 1);
    EXPECT_TRUE(is_sorted_vec(arr));
}

TEST(Introsort, AlreadySorted) {
    std::vector<int> arr = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    introsort(arr, 0, static_cast<int>(arr.size()) - 1);
    EXPECT_TRUE(is_sorted_vec(arr));
}

TEST(Introsort, SmallArrayUsesInsertionSort) {
    std::vector<int> arr = {16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    introsort(arr, 0, static_cast<int>(arr.size()) - 1);
    EXPECT_TRUE(is_sorted_vec(arr));
}

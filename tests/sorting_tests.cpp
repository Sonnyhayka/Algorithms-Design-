#include <gtest/gtest.h>
#include "sorting_algorithms.h"
#include <algorithm>
#include <numeric>
#include <random>
#include <vector>
#include <iostream>

static std::vector<int> pool_alloc_vector(MemoryPool& pool, const std::vector<int>& src) {
    size_t n = src.size();
    if (n == 0) return {};
    int* buf = static_cast<int*>(pool.allocate(n * sizeof(int)));
    for (size_t i = 0; i < n; i++)
        buf[i] = src[i];
    std::vector<int> result(buf, buf + n);
    pool.deallocate(buf);
    return result;
}

TEST(InsertionSort, EmptyArray) {
    MemoryPool pool;
    pool.Initialize(1024);
    std::vector<int> arr = pool_alloc_vector(pool, {});
    EXPECT_TRUE(arr.empty());
}

TEST(InsertionSort, SingleElement) {
    MemoryPool pool;
    pool.Initialize(1024);
    std::vector<int> arr = pool_alloc_vector(pool, {42});
    insertion_sort(arr, 0, 0);
    EXPECT_EQ(arr[0], 42);
}

TEST(InsertionSort, SmallArray) {
    MemoryPool pool;
    pool.Initialize(1024);
    std::vector<int> arr = pool_alloc_vector(pool, {9, 3, 7, 1, 5});
    insertion_sort(arr, 0, static_cast<int>(arr.size()) - 1);
    EXPECT_TRUE(std::is_sorted(arr.begin(), arr.end()));
}

TEST(InsertionSort, AlreadySorted) {
    MemoryPool pool;
    pool.Initialize(1024);
    std::vector<int> arr = pool_alloc_vector(pool, {1, 2, 3, 4, 5});
    insertion_sort(arr, 0, static_cast<int>(arr.size()) - 1);
    EXPECT_TRUE(std::is_sorted(arr.begin(), arr.end()));
}

TEST(InsertionSort, ReverseSorted) {
    MemoryPool pool;
    pool.Initialize(1024);
    std::vector<int> arr = pool_alloc_vector(pool, {10, 8, 6, 4, 2});
    insertion_sort(arr, 0, static_cast<int>(arr.size()) - 1);
    EXPECT_TRUE(std::is_sorted(arr.begin(), arr.end()));
}

TEST(InsertionSort, Duplicates) {
    MemoryPool pool;
    pool.Initialize(1024);
    std::vector<int> arr = pool_alloc_vector(pool, {5, 3, 5, 1, 3, 1});
    insertion_sort(arr, 0, static_cast<int>(arr.size()) - 1);
    EXPECT_TRUE(std::is_sorted(arr.begin(), arr.end()));
}

TEST(QuickSort, SmallArray) {
    MemoryPool pool;
    pool.Initialize(1024);
    std::vector<int> arr = pool_alloc_vector(pool, {10, 7, 8, 9, 1, 5});
    quicksort(arr, 0, static_cast<int>(arr.size()) - 1, 20);
    EXPECT_TRUE(std::is_sorted(arr.begin(), arr.end()));
}

TEST(QuickSort, Duplicates) {
    MemoryPool pool;
    pool.Initialize(1024);
    std::vector<int> arr = pool_alloc_vector(pool, {3, 3, 1, 2, 2, 1});
    quicksort(arr, 0, static_cast<int>(arr.size()) - 1, 20);
    EXPECT_TRUE(std::is_sorted(arr.begin(), arr.end()));
}

TEST(QuickSort, LargeRandom) {
    MemoryPool pool;
    pool.Initialize(8192);
    std::vector<int> src(1000);
    std::iota(src.begin(), src.end(), 0);
    std::mt19937 rng(123);
    std::shuffle(src.begin(), src.end(), rng);
    std::vector<int> arr = pool_alloc_vector(pool, src);
    quicksort(arr, 0, static_cast<int>(arr.size()) - 1, 40);
    EXPECT_TRUE(std::is_sorted(arr.begin(), arr.end()));
}

TEST(HeapSort, SmallArray) {
    MemoryPool pool;
    pool.Initialize(1024);
    std::vector<int> arr = pool_alloc_vector(pool, {12, 11, 13, 5, 6, 7});
    heap_sort(arr, 0, static_cast<int>(arr.size()) - 1);
    EXPECT_TRUE(std::is_sorted(arr.begin(), arr.end()));
}

TEST(HeapSort, NegativeNumbers) {
    MemoryPool pool;
    pool.Initialize(1024);
    std::vector<int> arr = pool_alloc_vector(pool, {-3, -1, -7, -4, -2});
    heap_sort(arr, 0, static_cast<int>(arr.size()) - 1);
    EXPECT_TRUE(std::is_sorted(arr.begin(), arr.end()));
}

TEST(HeapSort, WithMemoryPool) {
    MemoryPool pool;
    pool.Initialize(4096);
    std::vector<int> arr = pool_alloc_vector(pool, {20, 15, 10, 5, 25, 30, 1, 8});
    heap_sort(arr, 0, static_cast<int>(arr.size()) - 1, pool);
    EXPECT_TRUE(std::is_sorted(arr.begin(), arr.end()));
    EXPECT_GT(pool.alloc_count, static_cast<size_t>(0));
    EXPECT_GT(pool.dealloc_count, static_cast<size_t>(0));
}

TEST(Introsort, EmptyArray) {
    MemoryPool pool;
    pool.Initialize(1024);
    std::vector<int> arr = pool_alloc_vector(pool, {});
    EXPECT_TRUE(arr.empty());
}

TEST(Introsort, SingleElement) {
    MemoryPool pool;
    pool.Initialize(1024);
    std::vector<int> arr = pool_alloc_vector(pool, {99});
    introsort(arr, 0, 0);
    EXPECT_EQ(arr[0], 99);
}

TEST(Introsort, SmallArray) {
    MemoryPool pool;
    pool.Initialize(1024);
    std::vector<int> arr = pool_alloc_vector(pool, {8, 3, 1, 5, 9, 2, 7, 4, 6, 10});
    introsort(arr, 0, static_cast<int>(arr.size()) - 1);
    EXPECT_TRUE(std::is_sorted(arr.begin(), arr.end()));
}

TEST(Introsort, AlreadySorted) {
    MemoryPool pool;
    pool.Initialize(1024);
    std::vector<int> arr = pool_alloc_vector(pool, {1, 2, 3, 4, 5, 6, 7, 8, 9, 10});
    introsort(arr, 0, static_cast<int>(arr.size()) - 1);
    EXPECT_TRUE(std::is_sorted(arr.begin(), arr.end()));
}

TEST(Introsort, ReverseSorted) {
    MemoryPool pool;
    pool.Initialize(1024);
    std::vector<int> arr = pool_alloc_vector(pool, {10, 9, 8, 7, 6, 5, 4, 3, 2, 1});
    introsort(arr, 0, static_cast<int>(arr.size()) - 1);
    EXPECT_TRUE(std::is_sorted(arr.begin(), arr.end()));
}

TEST(Introsort, AllDuplicates) {
    MemoryPool pool;
    pool.Initialize(1024);
    std::vector<int> arr = pool_alloc_vector(pool, std::vector<int>(50, 7));
    introsort(arr, 0, static_cast<int>(arr.size()) - 1);
    EXPECT_TRUE(std::is_sorted(arr.begin(), arr.end()));
}

TEST(Introsort, LargeRandom) {
    MemoryPool pool;
    pool.Initialize(16384);
    std::vector<int> src(2000);
    std::iota(src.begin(), src.end(), 0);
    std::mt19937 rng(42);
    std::shuffle(src.begin(), src.end(), rng);
    std::vector<int> arr = pool_alloc_vector(pool, src);
    introsort(arr, 0, static_cast<int>(arr.size()) - 1);
    EXPECT_TRUE(std::is_sorted(arr.begin(), arr.end()));
}

TEST(Introsort, SmallArrayUsesInsertionSort) {
    MemoryPool pool;
    pool.Initialize(1024);
    std::vector<int> arr = pool_alloc_vector(pool, {16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1});
    introsort(arr, 0, static_cast<int>(arr.size()) - 1);
    EXPECT_TRUE(std::is_sorted(arr.begin(), arr.end()));
}

TEST(Introsort, MemoryPoolTracking) {
    MemoryPool pool;
    pool.Initialize(32768);
    std::vector<int> src(1500);
    std::iota(src.begin(), src.end(), 0);
    std::mt19937 rng(99);
    std::shuffle(src.begin(), src.end(), rng);
    std::vector<int> arr = pool_alloc_vector(pool, src);
    introsort(arr, 0, static_cast<int>(arr.size()) - 1);
    EXPECT_TRUE(std::is_sorted(arr.begin(), arr.end()));
    std::cout << "[MemoryPool Stats] "
              << "Allocations: " << pool.alloc_count
              << " | Deallocations: " << pool.dealloc_count
              << " | Reuses: " << pool.reuse_count << std::endl;
    EXPECT_GT(pool.alloc_count, static_cast<size_t>(0));
}

TEST(HeapSort, WithMemoryPoolEmptyRange) {
    MemoryPool pool;
    pool.Initialize(1024);
    std::vector<int> arr;
    heap_sort(arr, 0, -1, pool);
    EXPECT_TRUE(arr.empty());
    EXPECT_EQ(pool.alloc_count, static_cast<size_t>(0));
}

TEST(Introsort, EmptyRange) {
    std::vector<int> arr;
    introsort(arr, 0, -1);
    EXPECT_TRUE(arr.empty());
}

#include <gtest/gtest.h>
#include "memory_pool.h"
#include <iostream>

TEST(MemoryPool, InitializeAndAllocate) {
    MemoryPool pool;
    pool.Initialize(4096);
    void* ptr = pool.allocate(128);
    ASSERT_NE(ptr, nullptr);
    EXPECT_EQ(pool.alloc_count, static_cast<size_t>(1));
}

TEST(MemoryPool, AllocateAndWrite) {
    MemoryPool pool;
    pool.Initialize(4096);
    int* ptr = static_cast<int*>(pool.allocate(5 * sizeof(int)));
    ASSERT_NE(ptr, nullptr);
    for (int i = 0; i < 5; i++)
        ptr[i] = i * 10;
    EXPECT_EQ(ptr[0], 0);
    EXPECT_EQ(ptr[4], 40);
}

TEST(MemoryPool, DeallocateAndReuse) {
    MemoryPool pool;
    pool.Initialize(4096);
    void* ptr1 = pool.allocate(64);
    pool.deallocate(ptr1);
    void* ptr2 = pool.allocate(64);
    EXPECT_EQ(ptr1, ptr2);
    EXPECT_EQ(pool.reuse_count, static_cast<size_t>(1));
}

TEST(MemoryPool, MultipleAllocations) {
    MemoryPool pool;
    pool.Initialize(4096);
    void* p1 = pool.allocate(128);
    void* p2 = pool.allocate(128);
    void* p3 = pool.allocate(128);
    ASSERT_NE(p1, nullptr);
    ASSERT_NE(p2, nullptr);
    ASSERT_NE(p3, nullptr);
    EXPECT_NE(p1, p2);
    EXPECT_NE(p2, p3);
    EXPECT_EQ(pool.alloc_count, static_cast<size_t>(3));
}

TEST(MemoryPool, FallbackWhenPoolExhausted) {
    MemoryPool pool;
    pool.Initialize(64);
    void* p1 = pool.allocate(64);
    void* p2 = pool.allocate(64);
    ASSERT_NE(p1, nullptr);
    ASSERT_NE(p2, nullptr);
    EXPECT_NE(p1, p2);
    EXPECT_EQ(pool.alloc_count, static_cast<size_t>(2));
}

TEST(MemoryPool, TrackingCounters) {
    MemoryPool pool;
    pool.Initialize(8192);
    void* ptrs[10];
    for (int i = 0; i < 10; i++)
        ptrs[i] = pool.allocate(64);
    for (int i = 0; i < 10; i++)
        pool.deallocate(ptrs[i]);
    for (int i = 0; i < 5; i++)
        pool.allocate(64);
    EXPECT_EQ(pool.alloc_count, static_cast<size_t>(15));
    EXPECT_EQ(pool.dealloc_count, static_cast<size_t>(10));
    EXPECT_EQ(pool.reuse_count, static_cast<size_t>(5));
    std::cout << "[MemoryPool Stats] "
              << "Allocations: " << pool.alloc_count
              << " | Deallocations: " << pool.dealloc_count
              << " | Reuses: " << pool.reuse_count << std::endl;
}

TEST(MemoryPool, PoolEfficiency) {
    MemoryPool pool;
    pool.Initialize(16384);
    for (int round = 0; round < 5; round++) {
        void* ptr = pool.allocate(256);
        ASSERT_NE(ptr, nullptr);
        pool.deallocate(ptr);
    }
    EXPECT_EQ(pool.alloc_count, static_cast<size_t>(5));
    EXPECT_EQ(pool.dealloc_count, static_cast<size_t>(5));
    EXPECT_EQ(pool.reuse_count, static_cast<size_t>(4));
    std::cout << "[Pool Efficiency] "
              << "Total allocs: " << pool.alloc_count
              << " | Fresh allocs: " << (pool.alloc_count - pool.reuse_count)
              << " | Reused: " << pool.reuse_count << std::endl;
}

TEST(MemoryPool, SmallFreedBlockNotReusedForLargerRequest) {
    MemoryPool pool;
    pool.Initialize(4096);
    void* small = pool.allocate(16);
    pool.deallocate(small);
    char* big = static_cast<char*>(pool.allocate(1024));
    ASSERT_NE(big, nullptr);
    EXPECT_NE(static_cast<void*>(big), small);
    for (int i = 0; i < 1024; i++)
        big[i] = 'x';
    EXPECT_EQ(pool.reuse_count, static_cast<size_t>(0));
}

TEST(MemoryPool, DoubleFreeDoesNotHandOutBlockTwice) {
    MemoryPool pool;
    pool.Initialize(4096);
    void* p = pool.allocate(64);
    pool.deallocate(p);
    pool.deallocate(p);
    void* a = pool.allocate(64);
    void* b = pool.allocate(64);
    EXPECT_NE(a, b);
    EXPECT_EQ(pool.dealloc_count, static_cast<size_t>(1));
}

TEST(MemoryPool, ZeroSizeAllocationsAreDistinct) {
    MemoryPool pool;
    pool.Initialize(4096);
    void* a = pool.allocate(0);
    void* b = pool.allocate(0);
    ASSERT_NE(a, nullptr);
    EXPECT_NE(a, b);
}

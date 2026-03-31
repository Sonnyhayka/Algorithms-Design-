#include <gtest/gtest.h>
#include "memory_pool.h"

TEST(MemoryPool, AllocateReturnsNonNull) {
    MemoryPool pool(128);
    int* ptr = pool.allocate(10);
    ASSERT_NE(ptr, nullptr);
}

TEST(MemoryPool, AllocateAndWrite) {
    MemoryPool pool(128);
    int* ptr = pool.allocate(5);
    ASSERT_NE(ptr, nullptr);
    for (int i = 0; i < 5; i++)
        ptr[i] = i * 10;
    EXPECT_EQ(ptr[0], 0);
    EXPECT_EQ(ptr[4], 40);
}

TEST(MemoryPool, DeallocateAndReuse) {
    MemoryPool pool(64);
    int* ptr1 = pool.allocate(10);
    pool.deallocate(ptr1);
    int* ptr2 = pool.allocate(10);
    EXPECT_EQ(ptr1, ptr2);
}

TEST(MemoryPool, MultipleAllocations) {
    MemoryPool pool(32);
    int* p1 = pool.allocate(8);
    int* p2 = pool.allocate(8);
    int* p3 = pool.allocate(8);
    ASSERT_NE(p1, nullptr);
    ASSERT_NE(p2, nullptr);
    ASSERT_NE(p3, nullptr);
    EXPECT_NE(p1, p2);
    EXPECT_NE(p2, p3);
}

TEST(MemoryPool, DefaultChunkSize) {
    MemoryPool pool;
    int* ptr = pool.allocate(0);
    ASSERT_NE(ptr, nullptr);
}

#include "memory_pool.h"

MemoryPool::MemoryPool()
    : alloc_count(0), dealloc_count(0), reuse_count(0),
      pool_size(0), offset(0) {}

MemoryPool::~MemoryPool() = default;

void MemoryPool::Initialize(size_t size) {
    pool_size = size;
    memory_block.reset(new char[size]);
    offset = 0;
    free_list.clear();
    fallback_allocs.clear();
    alloc_count = 0;
    dealloc_count = 0;
    reuse_count = 0;
}

void* MemoryPool::allocate(size_t size) {
    alloc_count++;
    if (!free_list.empty()) {
        void* ptr = free_list.back();
        free_list.pop_back();
        reuse_count++;
        return ptr;
    }
    if (memory_block && offset + size <= pool_size) {
        void* ptr = memory_block.get() + offset;
        offset += size;
        return ptr;
    }
    fallback_allocs.push_back(std::unique_ptr<char[]>(new char[size]));
    return fallback_allocs.back().get();
}

void MemoryPool::deallocate(void* ptr) {
    if (ptr) {
        dealloc_count++;
        free_list.push_back(ptr);
    }
}

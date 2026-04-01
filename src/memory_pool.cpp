#include "memory_pool.h"
#include <cstring>

MemoryPool::MemoryPool()
    : alloc_count(0), dealloc_count(0), reuse_count(0),
      pool_size(0), memory_block(nullptr), offset(0) {}
// Destructor to free allocated memory
MemoryPool::~MemoryPool() {
    delete[] memory_block;
    for (void* ptr : fallback_allocs)
        delete[] static_cast<char*>(ptr);
}
// Initialize the memory pool with a specified size
void MemoryPool::Initialize(size_t size) {
    delete[] memory_block;
    pool_size = size;
    memory_block = new char[size];
    offset = 0;
    free_list.clear();
    fallback_allocs.clear();
    alloc_count = 0;
    dealloc_count = 0;
    reuse_count = 0;
}
// Allocate memory from the pool or fallback to heap if pool is exhausted
void* MemoryPool::allocate(size_t size) {
    alloc_count++;
    if (!free_list.empty()) {
        void* ptr = free_list.back();
        free_list.pop_back();
        reuse_count++;
        return ptr;
    }
    // Check if there is enough space in the pool
    if (memory_block && offset + size <= pool_size) {
        void* ptr = memory_block + offset;
        offset += size;
        return ptr;
    }
    // Fallback to heap allocation if pool is exhausted
    char* ptr = new char[size];
    fallback_allocs.push_back(ptr);
    return ptr;
}
// Deallocate memory back to the pool
void MemoryPool::deallocate(void* ptr) {
    if (ptr) {
        dealloc_count++;
        free_list.push_back(ptr);
    }
}

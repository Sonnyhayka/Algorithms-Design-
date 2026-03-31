#include "memory_pool.h"

MemoryPool::MemoryPool(size_t chunk_size) : chunk_size(chunk_size) {}

MemoryPool::~MemoryPool() {
    for (int* ptr : pool)
        delete[] ptr;
}

int* MemoryPool::allocate(size_t size) {
    if (!free_list.empty()) {
        int* ptr = free_list.back();
        free_list.pop_back();
        return ptr;
    }
    int* ptr = new int[size > 0 ? size : chunk_size];
    pool.push_back(ptr);
    return ptr;
}

void MemoryPool::deallocate(int* ptr) {
    if (ptr)
        free_list.push_back(ptr);
}

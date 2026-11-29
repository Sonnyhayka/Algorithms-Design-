#include "memory_pool.h"
#include <algorithm>
#include <new>

MemoryPool::MemoryPool()
    : alloc_count(0), dealloc_count(0), reuse_count(0),
      pool_size(0), offset(0) {}

MemoryPool::~MemoryPool() = default;

void MemoryPool::Initialize(size_t size) {
    pool_size = size;
    memory_block.reset(new char[size]);
    offset = 0;
    free_list.clear();
    block_sizes.clear();
    fallback_allocs.clear();
    alloc_count = 0;
    dealloc_count = 0;
    reuse_count = 0;
}

void* MemoryPool::allocate(size_t size) {
    alloc_count++;
    const size_t align = alignof(std::max_align_t);
    if (size == 0)
        size = 1;
    if (size > static_cast<size_t>(-1) - align)
        throw std::bad_alloc();
    size = (size + align - 1) & ~(align - 1);
    for (size_t i = free_list.size(); i > 0; i--) {
        void* ptr = free_list[i - 1];
        if (block_sizes[ptr] >= size) {
            free_list.erase(free_list.begin() + (i - 1));
            reuse_count++;
            return ptr;
        }
    }
    if (memory_block && size <= pool_size - offset) {
        void* ptr = memory_block.get() + offset;
        offset += size;
        block_sizes[ptr] = size;
        return ptr;
    }
    fallback_allocs.push_back(std::unique_ptr<char[]>(new char[size]));
    block_sizes[fallback_allocs.back().get()] = size;
    return fallback_allocs.back().get();
}

void MemoryPool::deallocate(void* ptr) {
    if (ptr && block_sizes.count(ptr) && std::find(free_list.begin(), free_list.end(), ptr) == free_list.end()) {
        dealloc_count++;
        free_list.push_back(ptr);
    }
}

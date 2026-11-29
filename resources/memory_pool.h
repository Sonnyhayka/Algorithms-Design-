#ifndef MEMORY_POOL_H
#define MEMORY_POOL_H

#include <cstddef>
#include <memory>
#include <unordered_map>
#include <vector>

class MemoryPool {
public:
    size_t alloc_count;
    size_t dealloc_count;
    size_t reuse_count;

    MemoryPool();
    ~MemoryPool();

    void Initialize(size_t size);
    void* allocate(size_t size);
    void deallocate(void* ptr);

private:
    size_t pool_size;
    std::unique_ptr<char[]> memory_block;
    size_t offset;
    std::vector<void*> free_list;
    std::unordered_map<void*, size_t> block_sizes;
    std::vector<std::unique_ptr<char[]>> fallback_allocs;
};

#endif

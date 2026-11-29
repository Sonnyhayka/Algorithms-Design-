# Algorithms Design

Small C++ library with a few sorting algorithms (insertion sort, quicksort, heap sort, introsort) and a simple memory pool, plus Google Test unit tests for all of them.

## Build and test

You need CMake 3.14+ and a C++17 compiler. Google Test is downloaded automatically the first time you configure.

```
cmake -S . -B build
cmake --build build -j
ctest --test-dir build --output-on-failure
```

## Usage

```cpp
#include "sorting_algorithms.h"

std::vector<int> v = {5, 2, 9, 1};
introsort(v, 0, static_cast<int>(v.size()) - 1);
```

All sort functions take the vector plus the first and last index to sort (inclusive).

The memory pool hands out chunks from one big block and reuses freed chunks when they are big enough:

```cpp
MemoryPool pool;
pool.Initialize(4096);
void* p = pool.allocate(128);
pool.deallocate(p);
```

If the pool runs out, it falls back to a normal heap allocation, so `allocate` never returns null.

## Layout

- `resources/` headers
- `src/` the sorts and the memory pool
- `tests/` unit tests

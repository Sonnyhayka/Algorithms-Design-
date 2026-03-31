add_library(algorithms_lib STATIC
    insertion_sort.cpp
    heap_sort.cpp
    quicksort.cpp
    introsort.cpp
    memory_pool.cpp
)

target_include_directories(algorithms_lib
    PUBLIC ${PROJECT_SOURCE_DIR}/resources
)

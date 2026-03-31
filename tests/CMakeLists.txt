# ── Unit tests ─────────────────────────────────────────────────────────

# Sorting algorithm tests
add_executable(sorting_tests
    sorting_tests.cpp
)
target_link_libraries(sorting_tests
    PRIVATE algorithms_lib GTest::gtest_main
)

# Memory pool tests
add_executable(memory_pool_tests
    memory_pool_tests.cpp
)
target_link_libraries(memory_pool_tests
    PRIVATE algorithms_lib GTest::gtest_main
)

# Register tests with CTest
include(GoogleTest)
gtest_discover_tests(sorting_tests)
gtest_discover_tests(memory_pool_tests)

add_executable(sorting_tests sorting_tests.cpp)
target_link_libraries(sorting_tests PRIVATE algorithms_lib GTest::gtest_main)

add_executable(memory_pool_tests memory_pool_tests.cpp)
target_link_libraries(memory_pool_tests PRIVATE algorithms_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(sorting_tests)
gtest_discover_tests(memory_pool_tests)

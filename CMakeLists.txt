cmake_minimum_required(VERSION 3.14)
project(AlgorithmsDesign
    VERSION 1.0.0
    DESCRIPTION "Algorithms Design - Sorting & Memory Pool"
    LANGUAGES CXX
)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ── Library target (sorting algorithms + memory pool) ──────────────────
add_subdirectory(src)

# ── Google Test ────────────────────────────────────────────────────────
option(BUILD_TESTS "Build the unit tests" ON)

if(BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG        v1.15.2
    )
    # Prevent GoogleTest from overriding our compiler/linker options
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    enable_testing()
    add_subdirectory(tests)
endif()

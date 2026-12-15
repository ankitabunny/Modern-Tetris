# Enable CMake's FetchContent module to download external dependencies.
include(FetchContent)

# Declare GoogleTest as a dependency and specify its download URL.
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)

# Enable shared runtime compatibility for Windows/MSVC.
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

# Download and make GoogleTest available to the project.
FetchContent_MakeAvailable(googletest)

# Create an executable for running Tetris unit tests.
add_executable(tetris_tests
    test_piece.cpp
)

# Link the test executable with Tetris core and GoogleTest.
target_link_libraries(tetris_tests PRIVATE tetris_core GTest::gtest_main)

# Include CMake's GoogleTest integration module.
include(GoogleTest)

# Automatically discover and register GoogleTest test cases with CTest.
gtest_discover_tests(tetris_tests)

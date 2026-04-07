cmake_minimum_required(VERSION 3.10)  # Update to a valid version like 3.10 or higher

# Ensure the minimum CMake policy version is set
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

# Set your project name
set(PROJECT_NAME_VAR stefandb)
project(${PROJECT_NAME_VAR})

# Define source files for the main executable
set(SRC_FILES
    src/main.cpp
)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)

# Fetch Google Test
include(FetchContent)
FetchContent_Declare(
  gtest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.14.0  # You can update this to a newer release if needed
)
FetchContent_MakeAvailable(gtest)

# Add your main executable
add_executable(${PROJECT_NAME_VAR}.exe ${SRC_FILES})

# Create a separate test executable (which links Google Test)
add_executable(${PROJECT_NAME_VAR}_test test/test_main.cpp)

# Link Google Test libraries to your test executable
target_link_libraries(${PROJECT_NAME_VAR}_test gtest gtest_main)

# Ensure the test executable can find Google Test headers
target_include_directories(${PROJECT_NAME_VAR}_test PUBLIC ${gtest_SOURCE_DIR}/googletest/include)

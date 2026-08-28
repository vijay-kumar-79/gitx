cmake_minimum_required(VERSION 3.20)
project(gitx VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Collect all source files
file(GLOB_RECURSE GITX_SOURCES src/*.cpp)

add_executable(gitx ${GITX_SOURCES})
target_include_directories(gitx PRIVATE include)

# Tests
option(BUILD_TESTS "Build tests" ON)
if(BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.14.0
    )
    FetchContent_MakeAvailable(googletest)

    enable_testing()
    file(GLOB_RECURSE TEST_SOURCES tests/*.cpp)
    # Collect library sources excluding main.cpp for tests
    file(GLOB_RECURSE GITX_LIB_SOURCES src/*.cpp)
    list(REMOVE_ITEM GITX_LIB_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp")
    add_executable(gitx_tests ${TEST_SOURCES})
    target_include_directories(gitx_tests PRIVATE include)
    target_link_libraries(gitx_tests PRIVATE gtest_main)
    # Link the library sources into the test executable
    target_sources(gitx_tests PRIVATE ${GITX_LIB_SOURCES})
    target_include_directories(gitx_tests PRIVATE src)
    include(GoogleTest)
    gtest_discover_tests(gitx_tests)
endif()

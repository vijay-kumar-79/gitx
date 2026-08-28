cmake_minimum_required(VERSION 3.20)
project(gitx VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Collect all source files
file(GLOB_RECURSE GITX_SOURCES src/*.cpp)

add_executable(gitx ${GITX_SOURCES})
target_include_directories(gitx PRIVATE include)

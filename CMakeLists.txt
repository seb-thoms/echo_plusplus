cmake_minimum_required(VERSION 3.20)

# Project definition
project(EchoPlusPlus 
    VERSION 0.1.0
    DESCRIPTION "High-performance Whisper inference engine for macOS"
    LANGUAGES CXX C)

# Require C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile commands for clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Apple Silicon optimizations
if(APPLE)
    set(CMAKE_OSX_ARCHITECTURES "arm64")
    set(CMAKE_OSX_DEPLOYMENT_TARGET "13.0")
    
    # Aggressive optimizations for release builds
    set(CMAKE_CXX_FLAGS_RELEASE "-O3 -march=native -ffast-math -fno-exceptions")
    set(CMAKE_CXX_FLAGS_DEBUG "-O0 -g -fsanitize=address -fsanitize=undefined")
endif()

# Options
option(BUILD_TESTS "Build unit tests" ON)
option(BUILD_BENCHMARKS "Build benchmarks" ON)
option(USE_METAL "Enable Metal acceleration" ON)
option(USE_CCACHE "Use ccache if available" ON)

# Use ccache if available
if(USE_CCACHE)
    find_program(CCACHE_PROGRAM ccache)
    if(CCACHE_PROGRAM)
        set_property(GLOBAL PROPERTY RULE_LAUNCH_COMPILE "${CCACHE_PROGRAM}")
    endif()
endif()

# Find packages
find_package(Threads REQUIRED)

# Find audio libraries
find_package(PkgConfig REQUIRED)
pkg_check_modules(PORTAUDIO REQUIRED portaudio-2.0)

# ONNX Runtime (we'll configure this properly later)
# For now, use homebrew's installation
set(ONNXRUNTIME_ROOT_PATH "/opt/homebrew")
find_path(ONNXRUNTIME_INCLUDE_DIRS onnxruntime_cxx_api.h 
    HINTS ${ONNXRUNTIME_ROOT_PATH}/include/onnxruntime/core/session)
find_library(ONNXRUNTIME_LIB onnxruntime 
    HINTS ${ONNXRUNTIME_ROOT_PATH}/lib)

# Metal framework
if(USE_METAL AND APPLE)
    find_library(METAL_FRAMEWORK Metal)
    find_library(METALKIT_FRAMEWORK MetalKit)
    find_library(METALPERFORMANCESHADERS_FRAMEWORK MetalPerformanceShaders)
endif()

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# Add subdirectories
add_subdirectory(src)

if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(BUILD_BENCHMARKS)
    add_subdirectory(benchmarks)
endif()

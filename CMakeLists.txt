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
option(BUILD_TESTS "Build unit tests" OFF)
option(BUILD_BENCHMARKS "Build benchmarks" OFF)
option(USE_METAL "Enable Metal acceleration" ON)
option(USE_CCACHE "Use ccache if available" ON)
option(USE_ONNXRUNTIME "Use ONNX Runtime" OFF)

# Use ccache if available
if(USE_CCACHE)
    find_program(CCACHE_PROGRAM ccache)
    if(CCACHE_PROGRAM)
        set_property(GLOBAL PROPERTY RULE_LAUNCH_COMPILE "${CCACHE_PROGRAM}")
    endif()
endif()

# Find packages
find_package(Threads REQUIRED)

# For macOS, we need to help CMake find Homebrew packages
if(APPLE)
    # Set Homebrew prefix
    execute_process(
        COMMAND brew --prefix
        OUTPUT_VARIABLE HOMEBREW_PREFIX
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )
    
    # Add Homebrew to search paths
    list(APPEND CMAKE_PREFIX_PATH "${HOMEBREW_PREFIX}")
    include_directories("${HOMEBREW_PREFIX}/include")
    link_directories("${HOMEBREW_PREFIX}/lib")
endif()

# Find PortAudio - try multiple methods
find_package(PkgConfig)
if(PkgConfig_FOUND)
    pkg_check_modules(PC_PORTAUDIO QUIET portaudio-2.0)
endif()

# Find PortAudio with multiple search strategies
find_path(PORTAUDIO_INCLUDE_DIR 
    NAMES portaudio.h
    PATHS 
        ${PC_PORTAUDIO_INCLUDE_DIRS}
        ${HOMEBREW_PREFIX}/include
        /opt/homebrew/include
        /opt/homebrew/Cellar/portaudio/19.7.0/include
        /usr/local/include
        /usr/include
)

find_library(PORTAUDIO_LIBRARY
    NAMES portaudio
    PATHS 
        ${PC_PORTAUDIO_LIBRARY_DIRS}
        ${HOMEBREW_PREFIX}/lib
        /opt/homebrew/lib
        /opt/homebrew/Cellar/portaudio/19.7.0/lib
        /usr/local/lib
        /usr/lib
)

if(PORTAUDIO_INCLUDE_DIR AND PORTAUDIO_LIBRARY)
    set(PORTAUDIO_FOUND TRUE)
    set(PORTAUDIO_INCLUDE_DIRS ${PORTAUDIO_INCLUDE_DIR})
    set(PORTAUDIO_LIBRARIES ${PORTAUDIO_LIBRARY})
    message(STATUS "Found PortAudio:")
    message(STATUS "  Include: ${PORTAUDIO_INCLUDE_DIR}")
    message(STATUS "  Library: ${PORTAUDIO_LIBRARY}")
else()
    message(FATAL_ERROR "PortAudio not found. Please install with: brew install portaudio")
endif()

# ONNX Runtime - optional for now
if(USE_ONNXRUNTIME)
    find_path(ONNXRUNTIME_INCLUDE_DIRS onnxruntime_cxx_api.h 
        HINTS 
            ${HOMEBREW_PREFIX}/include/onnxruntime/core/session
            /opt/homebrew/include/onnxruntime/core/session
    )
    find_library(ONNXRUNTIME_LIB onnxruntime 
        HINTS 
            ${HOMEBREW_PREFIX}/lib
            /opt/homebrew/lib
    )
    
    if(NOT ONNXRUNTIME_INCLUDE_DIRS OR NOT ONNXRUNTIME_LIB)
        message(WARNING "ONNX Runtime not found. Disabling ONNX support.")
        set(USE_ONNXRUNTIME OFF)
    endif()
endif()

# Metal framework
if(USE_METAL AND APPLE)
    find_library(METAL_FRAMEWORK Metal REQUIRED)
    find_library(METALKIT_FRAMEWORK MetalKit REQUIRED)
    find_library(METALPERFORMANCESHADERS_FRAMEWORK MetalPerformanceShaders REQUIRED)
    
    if(METAL_FRAMEWORK)
        message(STATUS "Found Metal frameworks")
    endif()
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
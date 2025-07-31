#!/bin/bash
set -e

BUILD_TYPE=${1:-Release}
BUILD_DIR="build-${BUILD_TYPE,,}"

echo "Building Echo++ Engine in ${BUILD_TYPE} mode..."

mkdir -p ${BUILD_DIR}
cd ${BUILD_DIR}

cmake .. -GNinja \
    -DCMAKE_BUILD_TYPE=${BUILD_TYPE} \
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

ninja -j$(sysctl -n hw.ncpu)

echo "Build complete! Executable: ${BUILD_DIR}/src/echo_plusplus"

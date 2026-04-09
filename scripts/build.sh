#!/bin/bash

set -e

# Configuration
BUILD_TYPE=${1:-Release}
BUILD_DIR="build_${BUILD_TYPE}"
INSTALL_DIR="install"

echo "=== Building Mini TSP Application ==="
echo "Build type: $BUILD_TYPE"
echo "Build directory: $BUILD_DIR"
echo ""

# Verify BLT submodule
if [ ! -f "tpl/umpire/blt/SetupBLT.cmake" ]; then
    echo "ERROR: BLT submodule not initialized!"
    echo "Run: git submodule update --init --recursive"
    exit 1
fi

# Create build directory
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

# Configure with CMake
cmake .. \
    -DCMAKE_BUILD_TYPE="$BUILD_TYPE" \
    -DCMAKE_INSTALL_PREFIX="../${INSTALL_DIR}" \
    -DBUILD_TESTS=ON

# Build
cmake --build . -j$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)

# Install
cmake --install .

echo ""
echo "=== Build Complete ==="
echo "Executable: ${INSTALL_DIR}/bin/tsp_solver"
echo "Tests: ${BUILD_DIR}/tests/run_tests"

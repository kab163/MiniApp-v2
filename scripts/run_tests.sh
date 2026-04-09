#!/bin/bash

BUILD_DIR=${1:-build_Release}

echo "=== Running TSP Tests ==="

if [ ! -d "$BUILD_DIR" ]; then
    echo "ERROR: Build directory $BUILD_DIR not found!"
    echo "Run ./scripts/build.sh first"
    exit 1
fi

cd "$BUILD_DIR"
ctest --output-on-failure --verbose

echo ""
echo "=== Running Sample Problem ==="
if [ -f "../data/cities_8.txt" ]; then
    ../install/bin/tsp_solver ../data/cities_8.txt
else
    echo "Sample data file not found. Skipping."
fi

#!/bin/bash

# Build script using CMake

set -e  # Exit on error

echo "=== Building with CMake ==="

# Create build directory if it doesn't exist
if [ ! -d "build" ]; then
    echo "Creating build directory..."
    mkdir -p build
fi

# Navigate to build directory
cd build

# Configure with CMake
echo "Configuring project with CMake..."
cmake ..

# Build the project
echo "Building project..."
cmake --build .

# Return to project root
cd ..

echo ""
echo "=== Build complete! ==="
echo "Binaries are in the out/ directory:"
ls -lh out/

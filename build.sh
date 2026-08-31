#!/usr/bin/env bash
# ZeroGit - One Command Build Script for Unix/Linux/macOS
# Zero external runtime dependencies. Built using standard C++17.

set -e

echo "==================================================="
echo "[ZeroGit] Building Zero-Dependency Version Control Engine"
echo "==================================================="

mkdir -p build
cmake -B build -S .
cmake --build build --config Release

echo ""
echo "==================================================="
echo "[SUCCESS] ZeroGit built successfully!"
echo "Executable: $(pwd)/build/zerogit"
echo "Run './build/zerogit' to get started."
echo "==================================================="

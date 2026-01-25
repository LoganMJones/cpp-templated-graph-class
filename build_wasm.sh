#!/bin/bash

# Build script for compiling DS&A classes to WebAssembly
# Requires Emscripten SDK: https://emscripten.org/docs/getting_started/downloads.html

set -e  # Exit on error

# Create output directory
mkdir -p web

echo "Building Graph module..."
emcc graph_wasm.cpp \
    -o web/graph.js \
    -std=c++20 \
    -O2 \
    -s WASM=1 \
    -s MODULARIZE=1 \
    -s EXPORT_NAME="createGraphModule" \
    -s ALLOW_MEMORY_GROWTH=1 \
    --bind

echo "Building BinaryTree module..."
emcc tree_wasm.cpp \
    -o web/tree.js \
    -std=c++20 \
    -O2 \
    -s WASM=1 \
    -s MODULARIZE=1 \
    -s EXPORT_NAME="createTreeModule" \
    -s ALLOW_MEMORY_GROWTH=1 \
    --bind

echo "Building LinkedList module..."
emcc list_wasm.cpp \
    -o web/list.js \
    -std=c++20 \
    -O2 \
    -s WASM=1 \
    -s MODULARIZE=1 \
    -s EXPORT_NAME="createListModule" \
    -s ALLOW_MEMORY_GROWTH=1 \
    --bind

echo "Building Hashtable module..."
emcc hash_wasm.cpp Hashtable.cpp \
    -o web/hash.js \
    -std=c++20 \
    -O2 \
    -s WASM=1 \
    -s MODULARIZE=1 \
    -s EXPORT_NAME="createHashModule" \
    -s ALLOW_MEMORY_GROWTH=1 \
    --bind

echo ""
echo "Build complete! Output in web/ directory"
echo "Files:"
ls -la web/*.js web/*.wasm 2>/dev/null || echo "  (check web/ folder)"

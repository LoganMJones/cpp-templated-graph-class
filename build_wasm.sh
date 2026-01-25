#!/bin/bash

# Build script for compiling Graph to WebAssembly
# Requires Emscripten SDK: https://emscripten.org/docs/getting_started/downloads.html

# Create output directory
mkdir -p web

# Compile to WebAssembly
emcc graph_wasm.cpp \
    -o web/graph.js \
    -std=c++17 \
    -O2 \
    -s WASM=1 \
    -s MODULARIZE=1 \
    -s EXPORT_NAME="createGraphModule" \
    -s ALLOW_MEMORY_GROWTH=1 \
    --bind

echo "Build complete! Output in web/ directory"
echo "Files: graph.js, graph.wasm"

# Templated Graph Class

A header-only C++ templated graph implementation using an adjacency list representation.

**[Live Demo](https://YOUR_USERNAME.github.io/cpp-templated-graph-class/web/)** - Try it in your browser (WebAssembly)

## Features

- **Templated** - Works with any data type (`char`, `int`, `std::string`, custom types)
- **Adjacency List** - Uses `std::unordered_map` for efficient vertex lookup
- **Path Finding** - Depth-first search to find paths between vertices
- **Header-Only** - Just include `Graph.hpp` to use

## API

### Constructors

```cpp
Graph<T>();           // Default: max 100 vertices
Graph<T>(int max);    // Custom max vertices
```

### Methods

| Method | Description |
|--------|-------------|
| `addVertex(const T& vertex)` | Add a vertex to the graph |
| `addEdge(const T& source, const T& target)` | Add a directed edge from source to target |
| `getPath(deque<T>& solution, const T& source, const T& target)` | Find a path using DFS |
| `vertexExists(const T& item)` | Check if a vertex exists |
| `getNumVertices()` | Get the current vertex count |

### Output

Supports `operator<<` for printing the graph structure.

## Usage

```cpp
#include "Graph.hpp"

int main() {
    Graph<char> g;

    // Add vertices
    g.addVertex('a');
    g.addVertex('b');
    g.addVertex('c');

    // Add edges (directed)
    g.addEdge('a', 'b');
    g.addEdge('b', 'c');

    // Find path
    std::deque<char> path;
    g.getPath(path, 'a', 'c');
    // path contains: a -> b -> c

    // Print graph
    std::cout << g;

    return 0;
}
```

## Build

```bash
g++ -std=c++17 -o main main.cpp
```

Requires C++17 for structured bindings.

## WebAssembly Demo

The graph class is also compiled to WebAssembly for browser use. See the [live demo](https://YOUR_USERNAME.github.io/cpp-templated-graph-class/web/).

To rebuild the WASM version (requires [Emscripten](https://emscripten.org/docs/getting_started/downloads.html)):

```bash
./build_wasm.sh
```

# Design & Guarantees

This document provides technical details about each data structure implementation: representation choices, invariants, complexity, and known limitations.

---

## Graph (`Graph.hpp`)

### Representation
- **Adjacency list** using `std::unordered_map<T, std::vector<T>>`
- Directed edges (asymmetric)
- Configurable maximum vertex count (default: 100)

### Invariants
- Each vertex appears as a key in the map exactly once
- Edge list may contain duplicate targets (multi-edges allowed)
- Adding an edge does not auto-create missing vertices

### Supported Operations
| Operation | Description |
|-----------|-------------|
| `addVertex(v)` | Add vertex if under max capacity |
| `addEdge(src, tgt)` | Add directed edge src → tgt |
| `vertexExists(v)` | Check if vertex exists |
| `getNumVertices()` | Return vertex count |
| `getPath(solution, src, tgt)` | DFS pathfinding |

### Complexity
| Operation | Average | Worst Case |
|-----------|---------|------------|
| `addVertex` | O(1) | O(1) |
| `addEdge` | O(1) | O(1) |
| `vertexExists` | O(1) | O(n) (hash collision) |
| `getPath` | O(V + E) | O(V + E) |

**Space:** O(V + E)

### Pathfinding Guarantees
⚠️ **`getPath` uses Depth-First Search (DFS)**
- Returns **some** path from source to target, **not necessarily the shortest**
- Returns empty deque if no path exists
- Path includes both source and target vertices
- Visits neighbors in adjacency list order (insertion order)

### Type Constraints
`T` must satisfy:
- Hashable (`std::hash<T>` must be defined)
- Equality comparable (`operator==`)
- Copyable
- Streamable (`operator<<`) for output operator

### Edge Cases & Failure Modes
| Scenario | Behavior |
|----------|----------|
| Add vertex at capacity | Silently ignored |
| Add edge with non-existent source | Creates empty entry (undefined behavior risk) |
| `getPath` with non-existent vertex | Undefined behavior |
| Self-loops | Allowed |
| Parallel edges | Allowed |

---

## Binary Search Tree (`BinaryTree.hpp`)

### Representation
- **Pointer-based binary tree**
- Each node contains: `item`, `left`, `right` pointers
- **Not self-balancing** (no AVL/Red-Black rebalancing)

### Invariants
- For any node: all values in left subtree < node value
- For any node: all values in right subtree ≥ node value
- **Duplicates are placed in the right subtree**

### Supported Operations
| Operation | Description |
|-----------|-------------|
| `insert(item)` | Insert maintaining BST property |
| `remove(item)` | Remove node (in-order predecessor replacement) |
| `find(item)` | Return pointer to node or nullptr |
| `preOrder(out)` | Pre-order traversal to stream |
| `inOrder(out)` | In-order traversal to stream |
| `postOrder(out)` | Post-order traversal to stream |
| `nodeCount()` | Return total node count |
| `height()` | Return tree height |
| `leavesCount()` | Return number of leaf nodes |

### Complexity
| Operation | Average | Worst Case (degenerate tree) |
|-----------|---------|------------------------------|
| `insert` | O(log n) | O(n) |
| `find` | O(log n) | O(n) |
| `remove` | O(log n) | O(n) |
| `nodeCount` | O(n) | O(n) |
| `height` | O(n) | O(n) |
| Traversals | O(n) | O(n) |

**Space:** O(n) for tree, O(h) stack space for recursive operations

### Balancing Guarantee
⚠️ **This BST does not self-balance**
- Inserting sorted data produces a degenerate (linear) tree
- Height can degrade from O(log n) to O(n)
- All operations degrade proportionally

### Type Constraints
`T` must satisfy:
- Comparable with `<`, `>`, `==` operators
- Copyable/assignable
- Default constructible

### Edge Cases & Failure Modes
| Scenario | Behavior |
|----------|----------|
| Empty tree operations | Traversals produce empty output; `height()` returns 0 |
| Remove non-existent item | No effect |
| `leavesCount()` on empty tree | Undefined (dereferences nullptr) |
| Duplicate values | Placed in right subtree; `find` returns first match |

### Removal Strategy
Uses **in-order predecessor** replacement:
- For nodes with two children, replaces with the rightmost node of the left subtree
- Maintains BST invariant

---

## Ordered Linked List (`LinkedList.hpp`)

### Representation
- **Singly linked list** with `front` and `back` pointers
- Maintains count for O(1) size queries
- **Always sorted in ascending order**

### Invariants
- Elements are ordered: front ≤ ... ≤ back
- `count` always equals actual node count
- `back->next` is always nullptr
- Empty list: `front == back == nullptr`, `count == 0`

### Supported Operations
| Operation | Description |
|-----------|-------------|
| `insert(item)` | Insert in sorted position |
| `remove(item)` | Remove first occurrence |
| `find(item)` | Return index or -1 |
| `get(pos)` | Return item at position |
| `getFirst()` / `getLast()` | Return endpoints |
| `size()` / `empty()` | Query list state |
| `clear()` | Remove all elements |
| `everyOtherOdd()` | Return list of elements at indices 0, 2, 4... |
| `everyOtherEven()` | Return list of elements at indices 1, 3, 5... |

### Complexity
| Operation | Time |
|-----------|------|
| `insert` | O(n) |
| `remove` | O(n) |
| `find` | O(n) |
| `get(i)` | O(i) |
| `getFirst` / `getLast` | O(1) |
| `size` / `empty` | O(1) |
| `clear` | O(n) |

**Space:** O(n)

### Type Constraints
`T` must satisfy:
- Comparable with `<`, `>`, `==` operators
- Copyable/assignable
- Default constructible
- Streamable (`operator<<`) for output operator

### Edge Cases & Failure Modes
| Scenario | Behavior |
|----------|----------|
| `get(pos)` out of bounds | Throws `std::out_of_range` |
| `getFirst()` / `getLast()` on empty | Throws `std::out_of_range` |
| `remove` non-existent item | No effect |
| Duplicate values | All stored; remove deletes first occurrence |

### Naming Note
`everyOtherOdd()` returns elements at **even indices** (0, 2, 4...) — the naming refers to position in a 1-based mental model.

---

## Hash Table (`Hashtable.h` / `Hashtable.cpp`)

### Representation
- **Array-based** with integer storage only
- **Open addressing** with **quadratic probing**: `index = (hash + i²) % capacity`
- Hash function: `value % capacity`
- Tombstone deletion (deleted slots marked with -1)

### Invariants
- Capacity is always a prime number (after resize)
- Load factor triggers resize before exceeding threshold
- Slot states: `0` = empty, `-1` = deleted, `>0` = occupied

### Supported Operations
| Operation | Description |
|-----------|-------------|
| `insert(value)` | Insert with auto-resize |
| `remove(value)` | Mark as deleted (tombstone) |
| `contains(value)` | Check existence |
| `indexOf(value)` | Return slot index or -1 |
| `size()` / `capacity()` | Query table state |
| `clear()` | Reset all slots |
| `resize()` | Double capacity to next prime |

### Complexity
| Operation | Average | Worst Case |
|-----------|---------|------------|
| `insert` | O(1) | O(n) (many collisions) |
| `contains` | O(1) | O(n) |
| `remove` | O(1) | O(n) |
| `indexOf` | O(1) | O(n) |
| `resize` | O(n) | O(n) |

**Space:** O(capacity)

### Probing Strategy
⚠️ **Uses quadratic probing, not linear probing**
```
probe sequence: hash, hash+1, hash+4, hash+9, hash+16, ...
formula: (hash + i²) % capacity
```

### Configuration
| Parameter | Default |
|-----------|---------|
| Capacity | 17 |
| Load factor threshold | 0.65 |

### Type Constraint
⚠️ **Stores `int` only** — this is not a templated container.

### Critical Limitations
| Limitation | Impact |
|------------|--------|
| **Cannot store 0** | Value 0 is used as "empty" marker |
| **Cannot store negative numbers** | Value -1 is "deleted" marker; negatives may conflict |
| Integer only | Not templated; no support for other types |

### Edge Cases & Failure Modes
| Scenario | Behavior |
|----------|----------|
| Insert 0 | Stored but may be treated as empty on lookup |
| Insert negative | May conflict with tombstone marker |
| Full table (100% load) | Insertion silently fails |
| Remove non-existent | No effect |

---

## Limitations & Scope

### What This Repository Contains
- **Four data structure implementations** written from scratch
- Focus on correctness and educational clarity over production optimization
- WebAssembly bindings for browser visualization (visualization harness only)

### What This Repository Does NOT Contain
- Production-grade error handling
- Thread safety
- Self-balancing trees (AVL, Red-Black)
- Graph algorithms beyond DFS pathfinding (no BFS, Dijkstra's, A*, etc.)
- Generic hash table (int-only)
- Comprehensive input validation

### Known Implementation Constraints

| Structure | Constraint |
|-----------|------------|
| Graph | DFS only; no shortest path guarantee |
| BST | Unbalanced; degrades to O(n) with sorted input |
| Linked List | Linear search; no indexing optimization |
| Hash Table | Int-only; cannot store 0 or negatives reliably |

### Educational Context
These implementations were authored as part of a Data Structures & Algorithms course. They demonstrate understanding of:
- Pointer manipulation and memory management
- Recursive algorithms
- Hash function design and collision resolution
- Tree traversals and BST properties

The web visualization layer exists solely to make these implementations interactive — it does not add algorithmic functionality.

---

## C++ Version Requirements

| Feature Used | Minimum Standard |
|--------------|------------------|
| Structured bindings (`auto const& [k, v]`) | C++17 |
| `std::unordered_map::contains()` | C++20 |
| `std::unordered_set::contains()` | C++20 |

Compile with `-std=c++20` for full compatibility.

# Binomial Heap Implementation

## Overview

This project implements a Binomial Heap in C++. A Binomial Heap is a priority queue data structure represented as a collection of binomial trees with distinct degrees, maintaining the min-heap property.

Each tree follows the structural properties of binomial trees, while the roots are stored in a linked list ordered by degree.

## Technologies

- C++
- Standard Template Library (STL)
- Pointers and linked lists
- Recursion
- Dynamic memory allocation

## Data Structure

The implementation consists of two main components:

- **Node** — represents a node in a binomial tree and stores:
  - `key` — the node's value.
  - `degree` — the number of children.
  - `parent` — pointer to the parent node.
  - `child` — pointer to the first child.
  - `sibling` — pointer to the next sibling.

- **BinomialHeap** — manages the forest of binomial trees through a pointer to the head of the root list.

The root list is maintained in ascending order of tree degrees. When two trees of the same degree are merged, the tree with the larger root key becomes a child of the tree with the smaller root key.

## Implemented Operations

- **Insertion** — adds a new node by creating a single-node binomial tree and merging it with the existing heap.
- **Deletion by key** — searches for a node, decreases its key to the minimum integer value, and removes it using minimum extraction.
- **Extract minimum** — removes the root with the smallest key, reverses its child list, and merges the resulting trees back into the heap.
- **Node counting** — calculates the total number of nodes across all binomial trees.
- **Tree counting** — returns the number of binomial trees in the heap.
- **Binary representation** — converts the number of trees into its binary representation.
- **Heap visualization** — displays the forest of binomial trees, including node keys and degrees.

## Additional Features

- Recursive depth-first search (DFS).
- Merging of root lists and binomial trees.
- Key adjustment while preserving the min-heap property.
- Dynamic memory management with a destructor.
- Interactive console menu for testing the operations.

## Project Structure

```text
binomial-heap-implementation/
├── main.cpp
└── README.md
```

## Running the Project

The source code uses Windows-specific console functions for setting the input and output encoding.

To compile with MinGW on Windows:

```bash
g++ main.cpp -o binomial_heap.exe
```

Run the executable:

```bash
binomial_heap.exe
```

The program provides a menu for inserting and deleting nodes, checking heap statistics, and displaying the current structure.

## Academic Context

This project was developed as Laboratory Work No. 5 for the **Discrete Structures** course.

**Topic:** Complex Data Structures (Binomial Trees)

**Author:** Tetiana Matviichuk  
**Group:** PT-23-1

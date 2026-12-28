# Hamiltonian paths in rectangular grids

[Header source](../../../include/graphs/rectangular_hamilton_path.hpp) · [All reference guides](../../headers.md)

Visit every cell of an unobstructed rectangular grid exactly once with orthogonal moves between two given cells.

## API

`rectangular_hamilton_path(rows, cols, start, finish)` returns a vector of zero-based (row, column) pairs in traversal order, including both endpoints. Both endpoints must be in the rectangle. An empty optional means the requested path is impossible.

## Correctness sketch

The rectangular-grid characterization combines checkerboard compatibility with three geometric obstructions. A line needs its two ends. In a two-wide grid, opposite cells across an interior rung separate the remaining graph. In a three-wide rectangle of even length, color the left corners white. The black endpoint cannot lie more than one column to the left of the white endpoint, and it cannot lie anywhere to the left of the white endpoint on the middle row.

For an acceptable instance, first try removing a two-cell-wide boundary strip whose removal leaves acceptable endpoints. Replace an edge along the exposed boundary with the long arc of the strip’s perimeter cycle. Otherwise, look for a separating cut and an edge across it that leaves two acceptable subproblems. Concatenate their paths through that edge. Irreducible rectangles have area at most 20 and use a bounded direct path search. [Itai, Papadimitriou, and Szwarcfiter, Hamilton Paths in Grid Graphs](https://doi.org/10.1137/0211056)

## Runnable example

```cpp
#include <iostream>

#include "graphs/rectangular_hamilton_path.hpp"

int main() {
    const auto path = cp::rectangular_hamilton_path(2, 2, {0, 0}, {1, 0});
    for (const auto& cell : *path) std::cout << cell[0] << ' ' << cell[1] << '\n';
}
```

```text
0 0
0 1
1 1
1 0
```

## Contest edge cases

A one-cell rectangle has a one-cell path. An odd-area rectangle needs two endpoints with the color of its top-left cell. Searching the cut positions and moving path vectors takes O(rows × cols × (rows+cols)) time in the worst case. Storage is O(rows × cols), including the path.

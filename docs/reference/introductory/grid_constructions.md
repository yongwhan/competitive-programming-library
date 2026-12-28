# Knight distances and constructive grid entries

[Header source](../../../include/introductory/grid_constructions.hpp) · [All reference guides](../../headers.md)

Count nonattacking knight pairs, compute mex entries, find finite-board knight distances, and recolor a grid.

## API

`nonattacking_knight_pairs(side)` counts unordered pairs on a square board. `mex_grid_entry(row, col)` returns the zero-based entry absent earlier in its own row and column. `corner_knight_distances(side)` returns row-major shortest distances from the top-left corner. `recolor_four_color_grid(grid)` takes a rectangular A–D grid and replaces each cell with a different letter, keeping side neighbors distinct.

## Correctness sketch

Subtract attacking pairs from all unordered pairs by counting 2 × 3 and 3 × 2 rectangles. For the mex construction, xor of row and column cannot appear earlier in either scan. Every smaller target differs in a highest bit that lets one of the two coordinates decrease while keeping the other fixed. Breadth-first knight search records the first visit to each square. Row-major recoloring excludes at most the old color and the new colors above and to the left.

## Runnable example

```cpp
#include <iostream>

#include "introductory/grid_constructions.hpp"

int main() {
    std::cout << cp::nonattacking_knight_pairs(3) << ' ' << cp::mex_grid_entry(2, 1) << ' ' << cp::corner_knight_distances(4)[6] << '\n';
}
```

```text
28 3 1
```

## Contest edge cases

Use nonnegative board dimensions, and keep knight-pair arithmetic within signed 64 bits. On small disconnected boards unreachable cells are marked -1. Single-entry calculations cost O(1), knight distances O(n²) time and space, and recoloring O(RC) time with constant working space beyond its grid. [CSES task](https://cses.fi/problemset/task/3217/)

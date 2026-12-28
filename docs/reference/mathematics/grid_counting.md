# Sparse grid paths, bishop placements, and grid completion

[Header source](../../../include/mathematics/grid_counting.hpp) · [All reference guides](../../headers.md)

Count sparse monotone paths, nonattacking bishops, or two disjoint permutations in a partially filled grid.

## API

- `nonattacking_bishop_placements<Mod>(side, bishops)` counts board placements.
- `sparse_grid_path_count<Mod>(rows, cols, traps)` counts right/down walks between opposite grid corners. Trap coordinates are zero-based.
- `two_permutation_grid_completions<Mod>(grid)` fills a square grid containing dots, A, and B. Each label must occur exactly once per row and column.

The two factorial-based routines require a prime modulus greater than the largest factorial index.

## Correctness sketch

Bishops on opposite colors are independent. On one color, the available opposite diagonals form nested sets when sorted by length. To put the next bishop on a diagonal of length L, choose any of the L opposite diagonals except the j−1 already used. For sparse paths, order the traps and subtract paths according to the first trap they hit.

A grid completion is a pair of permutations that cannot occupy the same cell. Overlaps between two unassigned entries form a matching in the common free rows and columns. The other potential overlaps occur at an already placed A or B. These two types of fixed positions use disjoint choices for each letter. Factor the inclusion-exclusion sum by the two letters once the number of common matches is known.

## Runnable example

```cpp
#include <iostream>

#include "mathematics/grid_counting.hpp"

int main() {
    std::cout << cp::nonattacking_bishop_placements<1'000'000'007>(5, 4) << '\n';
    std::cout << cp::sparse_grid_path_count<1'000'000'007>(3, 3, {{1, 1}}) << '\n';
}
```

```text
2728
2
```

## Contest edge cases

Opposite board colors contribute by convolution. Sparse grid paths take O(R+C+m²) time for m traps, and grid completion takes O(n²) time and O(n) working space. A trap on either path endpoint gives zero.

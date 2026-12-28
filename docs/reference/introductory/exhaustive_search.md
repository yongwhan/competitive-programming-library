# Split, queen, and Hamiltonian grid search

[Header source](../../../include/introductory/exhaustive_search.hpp) · [All reference guides](../../headers.md)

Balance a small partition, place queens around reserved cells, or count paths matching a direction pattern.

## API

`minimum_weight_partition_difference(weights)` works on up to 20 nonnegative weights. `count_subsets_with_sum(weights, target)` counts indexed subsets, including the empty subset, for at most 40 signed weights with representable intermediate sums. `count_eight_queens(board, blocked)` counts arrangements in an 8 × 8 board. `count_grid_path_descriptions(path)` accepts a 48-character pattern from D, U, L, R and ?. It counts Hamiltonian paths from the top-left to the bottom-left of a 7 × 7 grid.

## Correctness sketch

Sum both halves of the weights separately and binary-search the closest complementary sum for each first-half sum. For an exact target, sort both lists and scan with two pointers, multiplying the numbers of repeated sums on a matching pair. Queens use bit sets for occupied columns and the diagonals that attack the next row. The path search marks border and visited cells unavailable. A move cannot split the remaining grid into two regions, and arrival at the goal before the last move cannot complete a Hamiltonian path.

## Runnable example

```cpp
#include <iostream>

#include "introductory/exhaustive_search.hpp"

int main() {
    std::cout << cp::minimum_weight_partition_difference({1, 2, 4}) << '\n';
}
```

```text
1
```

## Contest edge cases

At least twice the sum of weights must fit in signed 64 bits. Split search takes at most O(n·2^ceil(n/2)) time and O(2^ceil(n/2)) space. Reserved queen squares forbid placement but do not block attacks. Grid search is exponential in the pattern length in the loose worst case, with a fixed 81-cell working board and at most 49 recursion frames. [CSES task](https://cses.fi/problemset/task/1625/)

Subset counting takes O(n·2^ceil(n/2)) time and O(2^ceil(n/2)) space. [CSES Meet in the Middle](https://cses.fi/problemset/task/1628/)

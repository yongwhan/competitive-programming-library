# Bubble sort, permutation reconstruction, and sorting costs

[Header source](../../../include/sorting-searching/permutation_tools.hpp) · [All reference guides](../../headers.md)

Predict bubble passes and evaluate permutations, subsequences, and adjacent-swap costs.

## API

- `bubble_sort_rounds(values)` counts the passes needed to sort. `after_bubble_sort_rounds(values, rounds)` returns the contents after a prescribed number of passes.
- `lexicographic_beautiful_permutation(n)` finds the lexicographically first permutation of 1 through n with no adjacent difference of one.
- `pyramid_array_swap_count(values)` takes distinct values and counts adjacent swaps to a single increasing-then-decreasing sequence.
- `permutation_common_subsequence(first, second)` returns an LCS of two zero-based permutations containing consecutive values from zero.
- `permutation_sorting_costs(values)` takes a zero-based permutation and gives the costs of adjacent swaps, arbitrary swaps, relocations, and moves to the front.

## Correctness sketch

Bubble passes move each displaced item left at most one place per pass, so stable sorted positions give the necessary count. A heap produces each intermediate output item by taking the smallest unused item within reach. In the beautiful permutation graph each vertex has at most two forbidden neighbors. Dirac’s theorem lets the greedy algorithm choose freely while at least six vertices remain, and enumeration handles the tail. In a pyramid, each value chooses between the costs of crossing larger values on its left or right. For permutation LCS, translate common values into positions and take an LIS. Inversions, cycles, LIS length, and an already ordered suffix of values give the four sorting costs.

## Runnable example

```cpp
#include <iostream>

#include "sorting-searching/permutation_tools.hpp"

int main() {
    std::cout << cp::bubble_sort_rounds({3, 2, 4, 1, 4}) << '\n';
    const auto beautiful = cp::lexicographic_beautiful_permutation(4);
    for (auto value : *beautiful) std::cout << value << '\n';
}
```

```text
3
2
4
1
3
```

## Contest edge cases

The beautiful permutation takes O(n) time with a constant-sized tail search. The other routines take O(n log(n+1)) time or better and O(n) space. The bubble routines preserve equal-value order.

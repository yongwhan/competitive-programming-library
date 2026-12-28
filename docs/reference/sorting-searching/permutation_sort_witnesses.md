# Permutation sorting witnesses

[Header source](../../../include/sorting-searching/permutation_sort_witnesses.hpp) · [All reference guides](../../headers.md)

Construct an optimal swap-round schedule, bounded reversal sequence, or two-stack assignment.

## API

All inputs are zero-based permutations.
- `permutation_swap_rounds(values)` returns a minimum number of rounds of disjoint position swaps.
- `permutation_sort_reversals(values)` returns half-open position ranges to reverse, with at most one range per item.
- `two_stack_sort_assignment(values)` returns labels 1 or 2 in input order or an empty optional.

## Correctness sketch

Two reflections factor each permutation cycle. A nontrivial cycle of length greater than two requires both rounds. For reversals, a treap keeps positions of stable node handles and brings each next value to the front of the remaining suffix. For two stacks, assign each item its earliest output time. Crossing input-to-output intervals require opposite labels. Two segment trees discover uncolored neighbors without materializing all crossings, and stack replay checks the final coloring.

## Runnable example

```cpp
#include <iostream>

#include "sorting-searching/permutation_sort_witnesses.hpp"

int main() {
    std::cout << cp::permutation_swap_rounds({1, 2, 0}).size() << '\n';
}
```

```text
2
```

## Contest edge cases

Swap rounds take O(n) time. Reversals take expected O(n log(n+1)) time. The two-stack construction takes O(n log(n+1)) time. Each routine uses O(n) space.

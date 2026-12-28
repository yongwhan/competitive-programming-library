# Component sizes, difference witnesses, and bounded selection

[Header source](../../../include/dynamic-programming/bounded_selection.hpp) · [All reference guides](../../headers.md)

Combine graph components, construct difference operations, or count and optimize bounded selections.

## API

- `component_group_sizes(n, edges)` marks attainable positive sizes of unions of connected components. Edges are zero-based.
- `zero_difference_operations(values)` takes at least two positive integers. It returns value pairs to replace by absolute differences until zero remains, or an empty optional.
- `bounded_knapsack_value(budget, items)` takes positive costs, signed item values, and copy limits.
- `bounded_group_spread_partitions<Mod>(values, budget)` counts partitions whose summed group ranges are at most the budget.

## Correctness sketch

Component sizes give a subset sum with repeated weights. Decompose multiplicities and shift packed reachability bits. For differences, a zero result corresponds to an equal-sum partition. Record predecessors for newly reachable sums and repeatedly cancel values from opposing groups. Knapsack residues turn the bounded transition into a sliding maximum. For group ranges, charge the distance across each sorted skill gap once per open group.

## Runnable example

```cpp
#include <iostream>

#include "dynamic-programming/bounded_selection.hpp"

int main() {
    std::cout << cp::bounded_knapsack_value(10, {{2, 8, 3}, {6, 5, 5}, {3, 4, 2}}) << '\n';
}
```

```text
28
```

## Contest edge cases

The subset sums use word shifts up to the target. Knapsack takes O(items × budget) time and O(budget) space. Group counting takes O(n²(budget+1)) time and O(n(budget+1)) space after sorting.

# Ranked weight comparisons and bit flips

[Header source](../../../include/data-structures/order_update_metrics.hpp) · [All reference guides](../../headers.md)

Track certain stack comparisons or the longest equal-bit run after a point update.

## API

- `RankedStackWeights(n).add(rank, left)` adds a positive coin with known zero-based rank. The result is the comparison of the left stack with the right stack, or `?` when the ordering is uncertain.
- `BinaryRunTracker(bits).flip(index)` toggles a zero-based bit and returns the longest equal-bit run. `longest()` reads the current maximum.

## Correctness sketch

Express each increasing coin weight as the sum of positive gaps up to its rank. The coefficients in the difference of the stack weights are signed suffix counts, updated by a range addition. A definite sign exists when those coefficients are all nonnegative or all nonpositive and at least one is nonzero. For bits, neighboring changes define the run boundaries. Flipping a bit toggles only its two incident boundaries, splitting or joining lengths.

## Runnable example

```cpp
#include <iostream>

#include "data-structures/order_update_metrics.hpp"

int main() {
    cp::BinaryRunTracker bits("001011");
    std::cout << bits.flip(2) << '\n';
}
```

```text
4
```

## Contest edge cases

Updates take O(log(n+1)) time and O(n) storage. Rank zero is the lightest coin. Bit flips at either end toggle one interior boundary, and a one-bit string always has maximum run length one.

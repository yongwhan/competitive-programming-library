# Adjacent equal-pair removals

[Header source](../../../include/dynamic-programming/equal_pair_removals.hpp) · [All reference guides](../../headers.md)

Count histories that delete a string by removing equal adjacent pairs.

## API

`adjacent_pair_removal_count<Mod>(text)` returns the count modulo a prime. The number of pairs must be smaller than the modulus. Different choices of positions are counted separately.

## Correctness sketch

Pair the leftmost character with a matching character at an odd offset. The enclosed substring must disappear before that pair can be deleted. Operations to its right can be interleaved freely with the enclosed deletions and the pair’s own deletion. Multiply the two interval counts by the binomial count of those interleavings.

## Runnable example

```cpp
#include <iostream>

#include "dynamic-programming/equal_pair_removals.hpp"

int main() {
    std::cout << cp::adjacent_pair_removal_count<1'000'000'007>("aabccb") << '\n';
}
```

```text
3
```

## Contest edge cases

An odd-length string gives zero, and the empty string has one history. The interval DP takes O(n³) time and O(n²) space.

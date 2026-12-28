# Domino tilings by column profiles

[Header source](../../../include/dynamic-programming/domino_tilings.hpp) · [All reference guides](../../headers.md)

Count tilings of a rectangle by two-cell dominoes.

## API

`domino_tiling_count<Mod>(rows, cols)` returns the number of tilings modulo a positive constant. The dimensions are nonnegative, and the shorter side must be at most 10.

## Correctness sketch

A mask records cells already covered by dominoes entering the column. Fill its first empty cell vertically within the column or horizontally into the next column. Precompute these outgoing profiles, then accumulate counts over columns. The final mask must be empty.

## Runnable example

```cpp
#include <iostream>

#include "dynamic-programming/domino_tilings.hpp"

int main() {
    std::cout << cp::domino_tiling_count<97>(3, 4) << '\n';
}
```

```text
11
```

## Contest edge cases

An empty rectangle has one tiling. An odd number of cells gives zero. With short side W, long side H and T valid mask transitions, a loose preprocessing bound is O(W · 3^W). The sweep takes O(H(2^W + T)) time, and storage is O(2^W + T). [CSES task](https://cses.fi/problemset/task/2181/)

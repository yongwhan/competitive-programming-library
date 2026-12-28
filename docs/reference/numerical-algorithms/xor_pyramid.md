# XOR pyramid rows and diagonal

[Header source](../../../include/numerical-algorithms/xor_pyramid.hpp) · [All reference guides](../../headers.md)

Compute the apex, left diagonal, or one entire row of an adjacent-XOR pyramid.

## API

`xor_pyramid_peak(bottom)` returns the topmost value. `xor_pyramid_diagonal(bottom)` returns the leftmost value of every row from bottom to top. `xor_pyramid_row(bottom, row)` returns the requested row, with row one at the top and row n at the bottom.

## Correctness sketch

One step maps each group to the xor of neighboring values. Two steps cancel the middle contribution and combine entries two apart. Repeated doubling gives the same identity for every power-of-two distance. The resulting apex includes exactly the bottom indices that are submasks of n−1. The left diagonal applies the same submask rule for every level, and a subset XOR transform computes those values together.

## Runnable example

```cpp
#include <iostream>
#include <vector>

#include "numerical-algorithms/xor_pyramid.hpp"

int main() {
    const std::vector<unsigned> bottom{2, 10, 5, 12};
    std::cout << cp::xor_pyramid_peak(bottom) << '\n';
    for (auto value : cp::xor_pyramid_row(bottom, 2)) std::cout << value << '\n';
}
```

```text
1
7
6
```

## Contest edge cases

A one-element bottom row is also the apex. Asking for the bottom row returns it unchanged. The apex takes O(n) time and O(1) extra space. The diagonal and a selected row take O(n log(n+1)) time and O(n) storage. [CSES XOR Pyramid Row](https://cses.fi/problemset/task/3195/)

# Min-plus convolution with a convex operand

[Header source](../../../include/dynamic-programming/min_plus_convolution.hpp) · [All reference guides](../../headers.md)

Combine two cost arrays when at least one has nondecreasing successive differences.

## API

- `cp::min_plus_convex(convex, arbitrary)` returns `c[k] = min(convex[k-j] + arbitrary[j])` over valid `j`.
- Either input may be empty. The first operand must be discrete convex. Addition and comparison must preserve the intended order and all sums must fit in the element type.
- Time is `O((n+m) log(n+m+1))`; space is `O(n+m)` including output.

## Correctness sketch

Represent the minimum for each output index as a matrix row with the arbitrary operand’s index as the column. The convex operand’s increasing differences make each larger column relatively cheaper as the row increases. Valid column intervals move right, so the leftmost minimizing column is nondecreasing. Use the same monotone row search as divide-and-conquer DP.

## Runnable example

```cpp
#include <iostream>
#include <vector>

#include "dynamic-programming/min_plus_convolution.hpp"

int main() {
    const std::vector<long long> convex{1, 0, 1}, arbitrary{3, 0};
    const auto result = cp::min_plus_convex(convex, arbitrary);
    for (const auto value : result) {
        std::cout << value << '\n';
    }
}
```

```text
4
1
0
1
```

## Contest edge cases

- The convex sequence can decrease before increasing. Convexity concerns differences, not the values themselves.
- Use only finite feasible states with this interface. Arithmetic on a sentinel can change which column minimizes a row.
- See [Min Plus Convolution (Convex and Arbitrary)](../../verification.md#min-plus-convolution-convex-arbitrary).

The same routine accepts two convex inputs. See the [convex-convex adapter](../../../examples/library-checker/min_plus_convolution_convex_convex.cpp).

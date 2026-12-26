# Longest increasing subsequence

[Header source](../../../include/dynamic-programming/longest_increasing_subsequence.hpp) · [All reference guides](../../headers.md)

Use to reconstruct a maximum-length strictly increasing subsequence while preserving input order.

## API

- `cp::longest_increasing_subsequence(values, less)` returns one list of **input indices**.
- The optional `less` comparator defines the ordering and must be a strict weak ordering. The default is `std::less<Value>`.
- Build time is O(n log(n + 1)) with O(n) extra space.

## Correctness sketch

For each achievable length, maintain the smallest possible tail under the chosen order. Replacing a tail with a smaller or equivalent one leaves at least as many options for future extensions. When an element extends a shorter tail or replaces a tail, save its predecessor. Those predecessor links form an actual subsequence of the maximum achievable length.

## Runnable example

Repeated 2s cannot both extend a strictly increasing subsequence.

```cpp
#include <iostream>
#include <vector>

#include "dynamic-programming/longest_increasing_subsequence.hpp"

int main() {
    const std::vector<int> values{3, 1, 2, 2, 5, 4};
    const auto sequence = cp::longest_increasing_subsequence(values);
    for (const auto index : sequence) {
        std::cout << values[index] << '\n';
    }
}
```

```text
1
2
4
```

## Contest edge cases

- Equal elements do not extend the subsequence. A nondecreasing variant needs a different search rule.
- Empty input gives an empty result. A maximum-length answer need not be unique.

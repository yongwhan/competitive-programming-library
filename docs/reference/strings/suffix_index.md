# Suffix index with adjacent LCPs

[Header source](../../../include/strings/suffix_index.hpp) · [All reference guides](../../headers.md)

## API

`cp::suffix_index(text)` returns `{order, lcp}`. The order holds the starting offsets of suffixes sorted by unsigned byte value. Entry `lcp[i]` compares offsets `order[i]` and `order[i+1]`.

The index uses O(n log²(n+1)) time and O(n) space. For O(n log(n+1)) construction and a standalone LCP routine, use the [radix-sorted suffix array](suffix_array.md).

## Correctness sketch

A suffix's first `2*w` bytes are determined by the ranks of its first and second `w`-byte prefixes. Rank zero marks a missing second half. Sorting those pairs and assigning contiguous ranks doubles the known prefix length until all suffixes have distinct ranks. The adjacent LCP pass reuses these ranks and drops the previous common length by at most one after shifting both suffixes forward.

## Runnable example

```cpp
#include <iostream>
#include "strings/suffix_index.hpp"

int main() {
    auto [order, lcp] = cp::suffix_index("banana");
    std::cout << order.front() << ' ' << lcp.front() << '\n';
}
```

```text
5 1
```

## Contest edge cases

- Empty and one-byte texts have no adjacent LCPs.
- Every byte value is supported, including zero bytes.
- All-equal text needs the full doubling schedule. Use the radix-sorted implementation when the input size or time limit makes comparison sorting unsuitable.

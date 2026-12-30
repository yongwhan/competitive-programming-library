# Suffix index with adjacent LCPs

[Header source](../../../include/strings/suffix_index.hpp) · [All reference guides](../../headers.md)

## API

`cp::suffix_index(text)` returns `{order, lcp}`. The order holds the starting offsets of suffixes sorted by unsigned byte value. Entry `lcp[i]` compares offsets `order[i]` and `order[i+1]`.

The index uses O(n) time and space. To build just the ordering, call [`suffix_array`](suffix_array.md).

## Correctness sketch

The wrapper calls [the induced suffix sorter](suffix_array.md) and passes its output to the adjacent LCP scan. Both routines use the same unsigned-byte ordering and zero-based offsets.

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
- All-equal text orders suffixes by increasing length, so the offsets are descending and the LCPs are 1 through n−1.

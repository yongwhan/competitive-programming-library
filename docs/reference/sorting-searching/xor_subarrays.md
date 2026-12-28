# XOR subarray extrema and support

[Header source](../../../include/sorting-searching/xor_subarrays.hpp) · [All reference guides](../../headers.md)

Find the largest xor of a nonempty contiguous range or enumerate all attainable range xors.

## API

`maximum_subarray_xor(values)` accepts unsigned 32-bit values and returns the maximum, or zero for empty input. `distinct_subarray_xors(values)` returns attainable nonempty range xors in ascending order. Its histogram size is the next power of two above the largest prefix xor.

## Correctness sketch

A subarray xor equals the xor of two prefix values. A binary trie chooses the opposite bit whenever an earlier prefix offers that choice, maximizing the current xor from high bits to low bits. For the full support, XOR autocorrelation counts all ordered prefix pairs. Every pair whose xor is nonzero uses two different prefixes. For xor zero, discard one self-pair per prefix and keep zero only when equal prefix values occur at different indices.

## Runnable example

```cpp
#include <iostream>

#include "sorting-searching/xor_subarrays.hpp"

int main() {
    std::cout << cp::maximum_subarray_xor({5, 1, 5, 9}) << '\n';
    for (auto value : cp::distinct_subarray_xors({7, 7})) std::cout << value << '\n';
}
```

```text
13
0
7
```

## Contest edge cases

An empty array has no attainable nonempty range xors. An input of a single nonzero word has no zero result. For n values and B bits, the maximum routine uses O(nB) time and space in the worst case. For a histogram of size M, support enumeration uses O(n + M log(M+1)) time and O(n+M) space. Ensure M times the squared number of prefixes fits signed 64-bit arithmetic. [CSES All Subarray Xors](https://cses.fi/problemset/task/3233/)

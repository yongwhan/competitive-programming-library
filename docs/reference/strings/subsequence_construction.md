# Shortest word with a prescribed subsequence count

[Header source](../../../include/strings/subsequence_construction.hpp) · [All reference guides](../../headers.md)

Construct a shortest binary word with a given number of distinct nonempty subsequences.

## API

`shortest_binary_subsequence_count_word(count)` returns a shortest binary string. Zero returns the empty string.

## Correctness sketch

Add one to each bucket of distinct subsequences ending in a given bit. Appending a bit replaces its augmented bucket with the sum of both buckets. The inverse subtracts the smaller bucket from the larger. For every possible final pair, the Euclidean algorithm checks reachability from (1,1) and counts inverse steps in batches. Replay the shortest inverse path in reverse.

## Runnable example

```cpp
#include <iostream>

#include "strings/subsequence_construction.hpp"

int main() {
    std::cout << cp::shortest_binary_subsequence_count_word(6).size() << '\n';
}
```

```text
3
```

## Contest edge cases

The two final bucket values sum to count+2, which must fit unsigned arithmetic. The search takes O(count log(count+2)) time and storage proportional to the returned length.

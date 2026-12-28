# Inverse Burrows–Wheeler transform

[Header source](../../../include/strings/inverse_burrows_wheeler.hpp) · [All reference guides](../../headers.md)

Reconstruct a string from the last column of its sorted rotations with a unique end marker.

## API

- `cp::inverse_burrows_wheeler(last, sentinel)` returns an optional string without the marker.
- The marker must occur exactly once and compare smaller than every other byte. The function compares bytes as unsigned values.
- An invalid marker or inconsistent rotation cycle returns an empty optional.

## Correctness sketch

Sorting the last column yields the first column. For any byte, its equal occurrences appear in the same relative order in the two columns. Matching each occurrence to its corresponding row gives the preceding rotation. Starting at the row whose last column contains the marker recovers the original bytes from back to front.

## Runnable example

```cpp
#include <iostream>
#include "strings/inverse_burrows_wheeler.hpp"

int main() {
    std::cout << *cp::inverse_burrows_wheeler("annb#aa", '#') << '\n';
}
```

```text
banana
```

## Contest edge cases

- The marker alone represents the empty string.
- Time and extra storage are `O(n + alphabet size)`. No rotations need to be materialized.

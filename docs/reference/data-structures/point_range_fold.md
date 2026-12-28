# Point update and range fold

[Header source](../../../include/data-structures/point_range_fold.hpp) · [All reference guides](../../headers.md)

Store values with an associative operation and a two-sided identity. The tree uses two slots per position, without requiring power-of-two padding.

## API

- Construct `cp::PointRangeFold(n, identity, combine)` in O(n) time and space. Every entry starts at the identity.
- Call `set(i, value)` to replace one entry or `fold(l, r)` to combine the half-open interval in its original order. Both operations take O(log n) time.
- An empty fold returns the identity. Indices must be within the initialized range.
- [Segment tree](segment_tree.md) builds from initial values in linear time and supports full-fold and boundary queries.

## Correctness sketch

The two cursors select disjoint nodes covering the interval. Nodes taken from the left extend the left accumulator, and nodes taken from the right precede the right accumulator. This preserves the original order for noncommutative operations and works with an unpadded leaf array.

## Runnable example

```cpp
#include <iostream>
#include <string>
#include <vector>
#include "data-structures/point_range_fold.hpp"

int main() {
    std::vector<std::string> words{"a", "b", "c"};
    cp::PointRangeFold tree(words.size(), std::string{}, [](const auto& a, const auto& b) {
        return a + b;
    });
    tree.set(0, words[0]);
    tree.set(1, "x");
    tree.set(2, words[2]);
    std::cout << tree.fold(0, 3) << '\n';
}
```

```text
axc
```

## Contest edge cases

- A zero-length tree accepts the empty fold. Point replacement requires an existing index.
- Both sides of the operation need the same neutral identity.
- The stated bounds assume a constant-time combine operation.

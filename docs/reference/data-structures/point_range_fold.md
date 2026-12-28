# Point update and range fold

[Header source](../../../include/data-structures/point_range_fold.hpp) · [All reference guides](../../headers.md)

Store values with an associative operation and a two-sided identity. The tree uses two slots per position, without requiring power-of-two padding.

## API

- Construct `cp::PointRangeFold(n, identity, combine)` in O(n) time and space. Every entry starts at the identity.
- Call `set(i, value)` to replace one entry or `fold(l, r)` to combine the half-open interval in its original order. Both operations take O(log n) time.
- An empty fold returns the identity. Indices must be within the initialized range.
- [Segment tree](segment_tree.md) builds from initial values in linear time and supports full-fold and boundary queries.

## Example

```cpp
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
    return tree.fold(0, 3) == "axc" ? 0 : 1;
}
```

# Segment tree

[Header source](../../../include/data-structures/segment_tree.hpp) · [All reference guides](../../headers.md)

Use for point replacement and ordered range folds under an associative operation.

## API

- Construct `cp::SegmentTree(values, identity, combine)`. The identity is neutral on both sides.
- `set(i, value)` replaces one element. `fold(begin, end)` combines `[begin, end)` from left to right.

## Correctness sketch

Each node stores the ordered fold of its interval. A point replacement recomputes exactly the ancestors of the changed leaf. Range queries partition the target range into tree intervals. Left-side intervals are appended and right-side intervals are prepended, preserving input order even when the operation is noncommutative.

## Runnable example

String concatenation uses an empty string as the identity and makes input order visible.

```cpp
#include <iostream>
#include <string>
#include <vector>

#include "data-structures/segment_tree.hpp"

int main() {
    const std::vector<std::string> values{"A", "B", "C", "D", "E"};
    const auto join = [](const std::string& a, const std::string& b) { return a + b; };
    cp::SegmentTree tree(values, std::string{}, join);
    tree.set(2, "x");
    std::cout << tree.fold(1, 4) << '\n';
}
```

```text
BxD
```

## Contest edge cases

- Empty folds return the identity, including on an empty tree.
- Minimum over signed data needs an upper-bound identity. Zero would incorrectly dominate positive values.
- The usual complexity assumes constant-time `combine`. String concatenation is for illustration and costs time proportional to the strings involved.

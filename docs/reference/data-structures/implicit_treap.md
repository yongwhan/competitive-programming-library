# Implicit treap

[Header source](../../../include/data-structures/implicit_treap.hpp) · [All reference guides](../../headers.md)

Maintain a dynamic sequence with position-based edits, range reversal, and ordered range folds.

## API

- Construct `cp::ImplicitTreap(values, identity, combine)` with an associative operation and a neutral value. An optional fourth argument sets the random seed.
- `insert(position, value)` inserts before a zero-based position, with `size()` allowed for append. `erase(position)` deletes a single existing item.
- `reverse(begin, end)` reverses the half-open interval `[begin, end)`. `fold(begin, end)` combines that interval in sequence order and returns the identity for an empty interval.

## Correctness sketch

The in-order traversal is the sequence, and parent priorities are at least their children's. Subtree sizes locate positions during splits. Merging two consecutive pieces picks the higher-priority root and preserves their order. To reverse an interval, split it out, swap its children and its two cached fold directions, then rejoin the pieces. Lazy reversal is pushed before inspecting a child, so a query combines items in their current sequence order.

## Runnable example

Reverse the middle two letters, insert a new letter before the last item, and erase the first letter. Concatenation shows the resulting order.

```cpp
#include <functional>
#include <iostream>
#include <string>
#include <vector>

#include "data-structures/implicit_treap.hpp"

int main() {
    const std::vector<std::string> values{"A", "B", "C", "D"};
    cp::ImplicitTreap sequence(values, std::string{}, std::plus<>{});
    sequence.reverse(1, 3);
    std::cout << sequence.fold(0, 4) << '\n';
    sequence.insert(3, "X");
    sequence.erase(0);
    std::cout << sequence.fold(0, sequence.size()) << '\n';
}
```

```text
ACBD
CBXD
```

## Contest edge cases

- A Cartesian-tree build takes `O(n)` time. Edits and folds take expected `O(log(n+1))` time with independently randomized priorities and constant-time value operations. The recursive helpers use stack space proportional to the current tree height and can take linear time for a degenerate shape.
- Duplicate values remain separate positions. Reversal of an empty or singleton range is valid, and the entire sequence may be empty.
- Fold queries can push lazy flags, so they take a mutable sequence. Use a wide enough value type for sums. [Library Checker adapter](../../../examples/library-checker/range_reverse_range_sum.cpp)

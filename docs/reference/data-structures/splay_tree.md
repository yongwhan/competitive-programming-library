# Splay tree

[Header source](../../../include/data-structures/splay_tree.hpp) · [All reference guides](../../headers.md)

Maintain an ordered set with ranks, selection, and neighboring keys.

## API

- `cp::SplayTree<Key, Compare>` orders unique keys with a strict weak ordering. `Compare` defaults to `std::less<Key>`.
- `insert(key)` and `erase(key)` return whether the set changed. `contains(key)` checks membership and `size()` returns the number of keys.
- `kth(k)` selects a zero-based position. `rank(key)` counts keys strictly before the given key, and `count_through(key)` includes equivalent keys. `lower_bound(key)` gives the first key at or after it, and `floor(key)` gives the last key at or before it. Selection and bounds return empty optionals when there is no answer. All these operations follow comparator order.

## Correctness sketch

Splay rotations move the accessed node to the root while preserving in-order traversal. Recomputing subtree sizes after each rotation makes rank and selection possible with one descent. After an unsuccessful search, the last visited node is a predecessor or successor. Splaying it splits the set around the insertion point. After erasing a root, splaying the largest key of its left subtree leaves that root with an empty right child, ready to attach the right subtree.

## Runnable example

Insert 8, 3, and 6. The second key is 6, and two keys are smaller than 8. After removing 6, the floor of 7 is 3 and its lower bound is 8.

```cpp
#include <iostream>

#include "data-structures/splay_tree.hpp"

int main() {
    cp::SplayTree<int> keys;
    keys.insert(8);
    keys.insert(3);
    keys.insert(6);
    std::cout << keys.kth(1).value() << ' ' << keys.rank(8) << '\n';
    keys.erase(6);
    std::cout << keys.floor(7).value() << ' ' << keys.lower_bound(7).value() << '\n';
}
```

```text
6 2
3 8
```

## Contest edge cases

- Operations take amortized `O(log n)` comparisons and rotations, with amortized allocation for insertions. A single search can take `O(n)`. Erased slots are reused, so space follows the largest live set.
- Duplicate insertions and absent deletions do not change the keys. A key is equivalent when neither compares before the other.
- Splaying changes the tree on lookup, so queries take a mutable set. The judge uses one-based selection, which the adapter converts to zero-based. [Library Checker adapter](../../../examples/library-checker/ordered_set.cpp)

For point assignments and range frequency queries, store pairs of value and index. Subtract ranks at the two half-open boundaries for the queried value. See the [Point Set Range Frequency adapter](../../../examples/library-checker/point_set_range_frequency.cpp).

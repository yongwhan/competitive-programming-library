# Persistent lazy segment tree

[Header source](../../../include/data-structures/persistent_lazy_segment_tree.hpp) · [All reference guides](../../headers.md)

Keep branching versions of a fixed-size array with ordered folds, range actions, and interval copies between versions.

## API

- Construct `cp::PersistentLazySegmentTree<Value, Action, Combine, Map, Compose>` with an initial vector, a two-sided identity, and the same callback laws as the [lazy segment tree](lazy_segment_tree.md).
- `initial_root()` returns the initial version. `apply(root, l, r, action)` returns a version with the action applied to `[l,r)`.
- `copy_range(destination, source, l, r)` returns a version with `[l,r)` taken from the source at the same indices and the rest taken from the destination.
- `fold(root, l, r)` reads the ordered aggregate and allocates no nodes. Old root handles stay valid. Use handles from the same instance.

## Correctness sketch

Each stored node includes its own pending action in its aggregate. A traversal carries an ancestor action separately, composing it after a node's older pending action when it descends. In an updated or copied version, a disjoint or fully covered subtree stops the traversal. It reuses the stored root or materializes a fresh root if it carries an ancestor action. Partial overlaps join new child roots in order. Original nodes are immutable, so a later edit cannot change an earlier version.

### Worked proof

Call the root for `[1,2,3]` A. Adding five everywhere creates root B for `[6,7,8]` with a pending tag. Copying positions `[1,3)` from B into A creates C for `[1,7,8]`. When the copy crosses a partition boundary, the source descent carries the five from B. Every fully contained subtree is transferred with that ancestor action applied. The portion outside the copy comes from A, including any actions on A's ancestors. Induct on the two child calls, then concatenate their ordered folds to recover the edited parent.

### Counterexample

Copy the same interval from B by assigning pointers to its old children and ignoring B's pending tag. The copied leaves still contain 2 and 3, so the new sum is 6 instead of 16. As a second check, branch again from A after the copy and verify it still sums to 6.

For 100,000 branching edits on 200,000 values, budget for the initial tree plus nodes allocated by each edit. A history of whole-range updates may keep very few new nodes per edit. Small overlapping ranges can allocate nodes on both boundaries. Keep a root ID per historical version and measure the expected update pattern if memory is tight. [Contest-scale history benchmark](../../../benchmarks/README.md)

## Runnable example

```cpp
#include <cstddef>
#include <iostream>
#include <vector>

#include "data-structures/persistent_lazy_segment_tree.hpp"

int main() {
    const auto add = [](long long a, long long b) { return a + b; };
    const auto map = [](long long delta, long long sum, std::size_t count) {
        return sum + delta * static_cast<long long>(count);
    };
    cp::PersistentLazySegmentTree<long long, long long, decltype(add), decltype(map), decltype(add)>
        tree(std::vector<long long>{1, 2, 3}, 0, add, map, add);
    const auto first = tree.initial_root();
    const auto edited = tree.apply(first, 0, 3, 5);
    const auto spliced = tree.copy_range(first, edited, 1, 3);
    std::cout << tree.fold(first, 0, 3) << ' ' << tree.fold(spliced, 0, 3) << '\n';
}
```

```text
6 16
```

## Contest edge cases

- With constant-time callbacks, construction takes linear time and space. Each operation takes logarithmic time. A changed version uses at most logarithmically many additional nodes. All allocated versions live until the tree is destroyed. The node pool grows in blocks to avoid copying existing versions during allocation.
- An empty update or copy returns the destination handle. Empty folds return the identity, including on an empty tree.
- Copying a whole interval can share its source root. Check chronological composition with two distinct overlapping affine actions. [Library Checker adapter](../../../examples/library-checker/persistent_range_affine_range_sum.cpp)

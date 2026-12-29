# Generic lazy segment tree

[Header source](../../../include/data-structures/lazy_segment_tree.hpp) · [All reference guides](../../headers.md)

Use for range actions such as assignment or affine updates when the tree can transform a node's aggregate without visiting its leaves.

## API

- Construct `cp::LazySegmentTree<Value, Action, Combine, Map, Compose>` with `values`, a two-sided identity, and three callbacks.
- `combine(left, right)` must be associative. `map(action, aggregate, length)` applies one action to a node. Mapping a concatenation must agree with mapping its pieces and combining them in order.
- `compose(newer, older)` must apply `older` first. `apply(l, r, action)` updates `[l, r)`; `set(i, value)` replaces a point.
- `fold(l, r)` combines the interval in order. It can push pending actions. `all_fold()` reads the full aggregate in constant time.

- `max_right(l, pred)` finds the largest `r` for which `pred(fold(l,r))` holds. `min_left(r, pred)` finds the smallest such `l`. The predicate must accept the identity, give consistent answers, and stay false when extending a failing range in the search direction. Each search takes `O(log(n+1))` time with constant-time callbacks.

## Correctness sketch

### When to choose it

Choose lazy propagation for updates over entire intervals when an action can transform an aggregate without visiting its elements and tags can be composed. Point replacement alone only needs the ordinary segment tree.

**The invariant.** A node's aggregate already reflects its pending action, even when that action has yet to reach its children. Before descending into a node, apply the pending action to both children and clear the parent tag. The aggregate stays correct because mapping the parent agrees with combining the separately mapped children. A point replacement pushes the tags on its path first, then replaces the leaf.

**Why composition order matters.** Suppose an older action adds 3 and a newer action doubles. The combined action is `2(x + 3) = 2x + 6`. Reversing the calls gives `2x + 3`. For an affine update `ax + b` on a segment of length `len`, map the stored sum to `a * sum + b * len`. When a new tag reaches a node that already has a tag, store `compose(newer, older)`. For example, applying both updates to `[1, 2]` gives `[8, 10]`. The parent sum is 18 before or after its tag is pushed.

**Cost.** The tree visits O(log(n+1)) nodes on interval boundaries and covers the interior with whole subtrees. Each push, compose, and recompute is constant time under the callback contract. A boundary search tests whole nodes in fold order and pushes on a single descending failure path.

### Worked proof

Let a node represent three values [2,5,7], with sum 14. Adding 4 to all three gives sum 14+3·4=26. Overwriting them with 1 gives sum 3. Applying the same tag to two child sums gives the parent result because child sums and lengths both add. By induction over visited nodes, every fully covered interval receives the update exactly once. Before a partial update or query, pushing the old tag to the children restores their summaries for the current array, so recomputing the parent recovers its exact aggregate.

Under addition and assignment, tags are affine maps with multiplier 1 or 0. Keep the time order explicit. After an addition of 4, an assignment to 1 leaves tag (0,1). After that assignment, a new addition of 4 leaves tag (0,5). The tag acts on the underlying element even if both children still hold values from before either update.

### Counterexample

An increment-only difference array can update two boundaries. Overwriting positions inside [2,5,7] with zeros also changes both internal differences. Also, using value zero as a sentinel for an absent set-tag makes assigning zero silently fail.

## Runnable example

Apply `2x + 1` to `[0, 3)` and then assign 8 over `[1, 4)`. The latter is the affine action `0x + 8`.

```cpp
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/lazy_segment_tree.hpp"

struct Affine { std::int64_t scale, shift; };

int main() {
    const std::vector<std::int64_t> values{1, 2, 3, 4};
    const auto combine = [](auto left, auto right) { return left + right; };
    const auto map = [](Affine action, std::int64_t sum, std::size_t length) {
        return action.scale * sum + action.shift * static_cast<std::int64_t>(length);
    };
    const auto compose = [](Affine newer, Affine older) {
        return Affine{newer.scale * older.scale, newer.scale * older.shift + newer.shift};
    };
    cp::LazySegmentTree<std::int64_t, Affine, decltype(combine), decltype(map), decltype(compose)>
        tree(values, 0, combine, map, compose);
    tree.apply(0, 3, {2, 1});
    tree.apply(1, 4, {0, 8});
    std::cout << tree.fold(1, 3) << '\n';
    tree.set(0, 5);
    std::cout << tree.all_fold() << '\n';
    std::cout << tree.min_left(4, [](auto sum) { return sum <= 16; }) << '\n';
}
```

```text
16
29
2
```

## Contest edge cases

- Empty updates do nothing and empty folds return the identity.
- Assignment followed by addition differs from addition followed by assignment. Test overlapping updates where order matters.
- Choose arithmetic that can hold values, aggregates, and composed updates. Use modular arithmetic in the callbacks if the problem requires it.

[Range Set Range Composite](../../verification.md#range-set-range-composite) assigns a single affine function to every position in an interval. Its node value is that function composed with itself once per element. After padding to a power of two, precompute one repeated-squaring table per assignment. Lazy tags store its offset and each node looks up the value for its length. The newer assignment replaces any pending one.

For [Range Affine Range Sum (Large Array)](../../verification.md#range-affine-range-sum-large-array), compress all query boundaries. Store each leaf’s original interval length beside its sum, so the constant part of an affine update is multiplied by the number of original positions.

### Checked exercise

Use [Range Updates and Sums](../../verification.md#cses-range-updates-and-sums). Set every value to 1, increment a strict subrange, then query the entire parent range and each child. When using the generic API, also test assigning zero.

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

Every stored aggregate includes its node's pending action before that action reaches the children. Composition preserves chronological order. Before accessing a subinterval or leaf, the tree pushes the action to the children, and the map law preserves their combined aggregate.

A boundary search accepts whole nodes in fold order until a candidate fails. It then descends toward the first failing leaf, preserving operand order when appending on the right or prepending on the left.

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

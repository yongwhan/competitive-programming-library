# Segment tree

[Header source](../../../include/data-structures/segment_tree.hpp) · [All reference guides](../../headers.md)

Use for point replacement and ordered range folds under an associative operation.

## API

- Construct `cp::SegmentTree(values, identity, combine)`. The identity is neutral on both sides.
- `set(i, value)` replaces one element. `fold(begin, end)` combines `[begin, end)` from left to right.

- `all_fold()` reads the full aggregate in constant time.

- `max_right(l, pred)` finds the largest `r` for which `pred(fold(l,r))` holds. `min_left(r, pred)` finds the smallest such `l`. The predicate must accept the identity, give consistent answers, and stay false when extending a failing range in the search direction. Each search takes `O(log(n+1))` time with constant-time callbacks.

## Correctness sketch

**The invariant.** Each node stores the ordered fold of its interval. A point replacement changes only one leaf and its ancestors. A query appends its left intervals and prepends its right intervals before joining the two accumulators. Using concatenation makes the ordering failure visible. If the right cover discovers `E` before `CD`, appending yields `ECD` even though the contiguous range is `CDE`.

**Why the boundary search can skip a subtree.** For `max_right(l, pred)`, the accumulated fold covers exactly the accepted prefix beginning at `l`. Test the accumulated fold followed by the next whole node. A passing test advances to the end of that node. On failure, descend through that node in left-to-right order. Maintain the same invariant and return the index of the first leaf that would make the predicate false. For `min_left`, visit nodes right to left and prepend each candidate. An accepted range cannot become valid again after a failing extension. With sum at most 4 and values `[5,-5]`, the first extension fails but the second passes, so this predicate is unsuitable for signed inputs.

**Cost.** The scan visits O(log(n+1)) whole nodes in the canonical interval cover and descends one search path of the same height. Point replacement and range fold also take O(log(n+1)) time. Construction and storage are O(n), assuming a constant-time combine.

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
    std::cout << tree.max_right(1, [](const auto& value) {
        return std::string("Bx").compare(0, value.size(), value) == 0;
    }) << '\n';
}
```

```text
BxD
3
```

## Contest edge cases

- Empty folds return the identity, including on an empty tree.
- Minimum over signed data needs an upper-bound identity. Zero would incorrectly dominate positive values.
- The usual complexity assumes constant-time `combine`. String concatenation is for illustration and costs time proportional to the strings involved.
- See the [AtCoder Segment Tree adapter](../../../examples/judges/atcoder_segment_tree.cpp) for locating the first value at least a threshold.

For a large array that starts at the identity, register all assignment indices up front and fold the compressed half-open range in index order. See the [Library Checker adapter](../../../examples/library-checker/point_set_range_composite_large_array.cpp).

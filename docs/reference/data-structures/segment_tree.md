# Segment tree

[Header source](../../../include/data-structures/segment_tree.hpp) · [All reference guides](../../headers.md)

Use for point replacement and ordered range folds under an associative operation.

## API

- Construct `cp::SegmentTree(values, identity, combine)`. The identity is neutral on both sides.
- `set(i, value)` replaces one element. `fold(begin, end)` combines `[begin, end)` from left to right.

- `all_fold()` reads the full aggregate in constant time.

- `max_right(l, pred)` finds the largest `r` for which `pred(fold(l,r))` holds. `min_left(r, pred)` finds the smallest such `l`. The predicate must accept the identity, give consistent answers, and stay false when extending a failing range in the search direction. Each search takes `O(log(n+1))` time with constant-time callbacks.

## Correctness sketch

### When to choose it

Choose a point-update segment tree when the combine operation is associative and its input order matters, or when a range aggregate such as minimum has no convenient inverse. Choose a Fenwick tree for ordinary additive sums and a sparse table for immutable range minima with enough memory.

**The invariant.** Each node stores the ordered fold of its interval. A point replacement changes only one leaf and its ancestors. A query appends its left intervals and prepends its right intervals before joining the two accumulators. Using concatenation makes the ordering failure visible. If the right cover discovers `E` before `CD`, appending yields `ECD` even though the contiguous range is `CDE`.

**Why the boundary search can skip a subtree.** For `max_right(l, pred)`, the accumulated fold covers exactly the accepted prefix beginning at `l`. Test the accumulated fold followed by the next whole node. A passing test advances to the end of that node. On failure, descend through that node in left-to-right order. Maintain the same invariant and return the index of the first leaf that would make the predicate false. For `min_left`, visit nodes right to left and prepend each candidate. An accepted range cannot become valid again after a failing extension. With sum at most 4 and values `[5,-5]`, the first extension fails but the second passes, so this predicate is unsuitable for signed inputs.

**Cost.** The scan visits O(log(n+1)) whole nodes in the canonical interval cover and descends one search path of the same height. Point replacement and range fold also take O(log(n+1)) time. Construction and storage are O(n), assuming a constant-time combine.

### Worked proof

For brackets, summarize a fragment by its matched pairs, unmatched opens, and unmatched closes. Scan from left to right and match a close whenever an open is available. Unmatched closes have no open before them, and remaining opens have no later close to claim. After this internal matching, only the left fragment's remaining opens can pair across the boundary. Pair them with the right fragment's remaining closes until either runs out.

To see why the greedy scan is optimal, take an optimal pairing that agrees with the decisions already made. If it skips the current close, either pair an unused open with this close or move a pair from a later close to this one. If it uses a different available open for this close, exchange the two opens. Both are earlier than the current and later closes. An optimal pairing can therefore agree with each greedy decision in turn. The counts after combining two summaries match the counts from scanning their concatenation, which proves associativity.

### Counterexample

The fragments `)(` and `()` each contain one of each bracket, but their answers are 0 and 2. Likewise, combining the single characters '(' then ')' yields a pair, whereas reversing the order yields zero. Both examples expose errors that a commutative test operation could miss.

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

### Checked exercise

Use [Sereja and Brackets](../../verification.md#codeforces-sereja-and-brackets). Explain why querying the whole string `)(())` returns 4, then try reversing the order of the right accumulator in a local copy.

# Implicit treap

[Header source](../../../include/data-structures/implicit_treap.hpp) · [All reference guides](../../headers.md)

Maintain a dynamic sequence with position-based edits, range reversal, and ordered range folds.

## API

- Construct `cp::ImplicitTreap(values, identity, combine)` with an associative operation and a neutral value. An optional fourth argument sets the random seed.
- `insert(position, value)` inserts before a zero-based position, with `size()` allowed for append. `erase(position)` deletes a single existing item.
- `split(count)` keeps the first `count` values and returns the suffix as a separate treap. Both pieces can be edited independently.
- `split_by(predicate)` keeps the longest prefix whose ordered fold satisfies the predicate. The predicate must accept the identity and, along this sequence, stay false after its first failure.
- `node_at(position)` returns an opaque handle to the element at a zero-based position. `position(handle)` returns its current zero-based rank in this sequence or an empty optional if the handle is stale or belongs to another sequence.
- `left.merge(std::move(right))` appends the right sequence and leaves it empty. `to_vector()` returns the values in sequence order.
- `reverse(begin, end)` reverses the half-open interval `[begin, end)`. `fold(begin, end)` combines that interval in sequence order and returns the identity for an empty interval.
- To enable updates, construct `cp::ImplicitTreap(values, identity, combine, update)` with a [lazy action](lazy_action.md). Pass an optional seed after the policy. `apply(begin, end, action)` updates every element in the half-open range, and an empty range is valid.

## Correctness sketch

The in-order traversal is the sequence, and parent priorities are at least their children's. Subtree sizes locate positions during splits. Merging two consecutive pieces picks the higher-priority root and preserves their order. To reverse an interval, split it out, swap its children and its two cached fold directions, then rejoin the pieces. Lazy reversal is pushed before inspecting a child, so a query combines items in their current sequence order. Predicate splits accumulate the fold of the skipped prefix and use subtree folds to test each branch. To look up a handle's rank, push pending reversals from its root toward the node, then add the sizes of all preceding subtrees along that path.

An update maps the node value and both cached fold orders when it is attached to a subtree. Pending actions compose in chronological order and are pushed before changing the subtree’s children, so later splits and merges cannot change which items an earlier action covered.

## Runnable example

Apply `2x + 1` to the first three items, assign 6 to the last three, and reverse the whole sequence. The result is `[6, 6, 6, 3]`. Print the whole sum and then the sum of the first three items.

```cpp
#include <functional>
#include <iostream>
#include <vector>

#include "data-structures/implicit_treap.hpp"

struct Affine {
    long long multiplier;
    long long offset;
};

int main() {
    const auto update = cp::make_lazy_action<Affine>(
        [](Affine action, long long sum, std::size_t length) {
            return action.multiplier * sum + action.offset * static_cast<long long>(length);
        },
        [](Affine newer, Affine older) {
            return Affine{newer.multiplier * older.multiplier,
                          newer.multiplier * older.offset + newer.offset};
        });

    cp::ImplicitTreap sequence(std::vector<long long>{1, 2, 3, 4}, 0LL, std::plus<>{}, update);
    sequence.apply(0, 3, {2, 1});
    sequence.apply(1, 4, {0, 6});
    sequence.reverse(0, 4);
    std::cout << sequence.fold(0, 4) << '\n';
    std::cout << sequence.fold(0, 3) << '\n';
}
```

```text
21
18
```

## Contest edge cases

- A Cartesian-tree build takes `O(n)` time. Edits and folds take expected `O(log(n+1))` time with independently randomized priorities and constant-time value operations. The recursive helpers use stack space proportional to the current tree height and can take linear time for a degenerate shape.
- Predicate splits and node-position operations have the same expected logarithmic bound as other edits, assuming constant-time folds and predicates. Splitting and merging pieces that share storage take expected `O(log(n+1))` time. Merging a separately constructed or copied suffix of size `m` adds `O(m)` to import its values using the destination's combine operation. Copying a treap copies its sequence. `to_vector()` takes linear time.
- Splitting at either endpoint is valid. Merging a treap with itself raises `std::invalid_argument`. Duplicate values remain separate positions. Reversal of an empty or singleton range is valid, and the entire sequence may be empty.
- Handles survive insertions, reversals, splits, and merges between pieces that share storage. Erasing a node or rebuilding it in a different arena invalidates its original handle. Copies create their own handles.
- Predicate monotonicity concerns the successive prefix folds. For example, a nonnegative prefix sum can use a budget threshold. A sum with signed updates may cross that threshold more than once.
- Fold queries can push lazy flags, so they take a mutable sequence. Use a wide enough value type for sums. [Library Checker reversal adapter](../../../examples/library-checker/range_reverse_range_sum.cpp) · [CSES Cut and Paste adapter](../../../examples/judges/cut_and_paste.cpp) · [SPOJ Robotic Sort adapter](../../../examples/judges/robotic_sort.cpp)
- An enabled range update takes expected `O(log(n+1))` time with constant-time callbacks. Pieces that share storage must use equivalent update callbacks when rejoined. [Library Checker affine updates adapter](../../../examples/library-checker/dynamic_sequence_range_affine_range_sum.cpp)

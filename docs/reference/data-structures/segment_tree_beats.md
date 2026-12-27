# Segment tree beats

[Header source](../../../include/data-structures/segment_tree_beats.hpp) · [All reference guides](../../headers.md)

Maintain exact range sums under mixed range addition, upper caps, and lower floors.

## API

- Construct `cp::SegmentTreeBeats(values)` from a vector of `std::int64_t` values. `size()` returns the number of entries.
- `range_add(l, r, x)` adds `x`. `range_chmin(l, r, x)` replaces each entry with `min(entry, x)`. `range_chmax(l, r, x)` replaces each entry with `max(entry, x)`.
- `range_sum(l, r)` returns the sum and can push deferred updates. All ranges are zero-based and half-open. An empty update does nothing and an empty sum is zero.
- Build and space are `O(n)`. Add and sum take `O(log(n+1))) per call. A sequence of `q` mixed operations takes `O((n+q) log²(n+1))` time.

## Correctness sketch

Store the sum, both extrema, their multiplicities, and the second distinct extremum in each direction. An upper cap between the second-largest and largest values changes only the maxima, so the sum changes by their multiplicity times the difference. A lower floor works symmetrically. If a cap reaches the second extremum, split the segment and recompute the summary from its children. Propagate pending addition before enforcing the parent's bounds. A uniform parent can assign its value directly to both children.

## Runnable example

```cpp
#include <iostream>

#include "data-structures/segment_tree_beats.hpp"

int main() {
    cp::SegmentTreeBeats tree({7, 1, 7, -2});
    tree.range_chmin(0, 3, 4);
    tree.range_chmax(1, 4, 2);
    tree.range_add(2, 4, -1);
    std::cout << tree.range_sum(0, 4) << '\n';
}
```

```text
10
```

## Contest edge cases

- The cap/floor operations use strict comparisons against the second extremum. Matching it merges two value groups, which requires descending to rebuild their counts.
- Signed 64-bit arithmetic must hold for values, pending additions, segment sums, and intermediate products during propagation. Check bounds on the whole operation sequence.
- For affine updates with no clipping, use the [generic lazy segment tree](lazy_segment_tree.md).
- Practice with [Range Chmin Chmax Add Range Sum](https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum). See the [USACO Guide](https://usaco.guide/adv/segtree-beats) for the amortized analysis.

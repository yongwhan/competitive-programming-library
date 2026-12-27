# Discrete Li Chao tree

[Header source](../../../include/data-structures/li_chao_tree.hpp) · [All reference guides](../../headers.md)

Maintain the minimum of affine functions while inserting lines or x-restricted line segments. A common DP form is `min_j(m[j] * x + b[j])`.

## API

- `cp::LiChaoTree(xs)` sorts and deduplicates all candidate query coordinates.
- `add_line({slope, intercept})` inserts a line everywhere. `add_segment(left, right, line)` inserts only on `[left,right)`.
- `minimum(x)` returns an optional. It is empty when x was absent from the constructor or no inserted line covers x.
- For `M` distinct coordinates, insertion of a line and queries take `O(log(M+1))`. A segment insertion takes `O(log²(M+1))`. Tree space is `O(M)` after coordinate compression.

## Correctness sketch

For a node interval, retain the better line at its midpoint. Two affine functions can change their relative order at most once, so the other line can improve the minimum only in one half. Insert it there. For a segment, insert the line at each canonical node fully covered by its coordinate range. A query checks each stored line along the leaf’s ancestor path.

## Runnable example

```cpp
#include <iostream>

#include "data-structures/li_chao_tree.hpp"

int main() {
    cp::LiChaoTree tree({-2, 0, 5});
    tree.add_line({1, 4});
    tree.add_segment(-2, 5, {-1, -3});
    std::cout << *tree.minimum(-2) << ' ' << *tree.minimum(5) << '\n';
}
```

```text
-1 9
```

## Contest edge cases

- Queries must be known as a set, but their order and subsequent inserts may interleave arbitrarily.
- Both the slope-times-x product and the final value must fit in signed 64-bit arithmetic on the line’s active coordinates.
- See [Line Add Get Min](../../verification.md#line-add-get-min), [Segment Add Get Min](../../verification.md#segment-add-get-min), and [Monster Game II](../../verification.md#cses-monster-game-ii).

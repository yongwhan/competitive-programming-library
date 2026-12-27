# Half-plane intersection

[Header source](../../../include/geometry/half_plane_intersection.hpp) · [All reference guides](../../headers.md)

Intersect directed half-planes and return a counterclockwise boundary within a caller-supplied square.

## API

- Call `cp::half_plane_intersection(planes, bound, eps)` with `cp::HalfPlane{p, dir}` values. The kept side is to the left of `dir` from `p`, including the boundary. Use finite points and nonzero directions.
- `bound` caps the result at `[-bound,bound]²`. Choose a finite positive bound that contains the required region. A nonpositive bound, infeasible system, or computed zero-area intersection returns an empty vector.
- The result has `cp::CirclePoint` vertices. Redundant boundary lines that meet at a corner can yield repeated vertices. Time is `O(n log n)` and auxiliary space is `O(n)`.

## Correctness sketch

Sort the bounding lines by direction and keep the most restrictive line among lines with identical directions. In angular order, a new half-plane can discard vertices only from the two ends of the active chain. Remove those ends while their adjacent-line intersection is outside the new half-plane. Close the chain after the scan and intersect adjacent active lines to obtain the boundary.

## Runnable example

```cpp
#include <iostream>

#include "geometry/half_plane_intersection.hpp"

int main() {
    const auto p = cp::half_plane_intersection({{{0,0},{1,0}}, {{0,0},{0,-1}},
                                                {{2,0},{-1,1}}}, 10);
    std::cout << p.size() << '\n';
}
```

```text
3
```

## Contest edge cases

- An unbounded feasible set is returned clipped to the chosen square. A segment or single-point feasible set has zero area and is reported empty.
- The outside test uses `eps` in coordinate units and defaults to `1e-12L`. Direction ordering and parallelism use the computed cross products without a tolerance. Keep differences and products finite. Almost-parallel lines can be numerically ill-conditioned.
- The [AOJ 1283 adapter](../../../examples/judges/aoj_most_distant_point.cpp) binary searches the inward offset of the island edges and tests the remaining half-plane intersection on all 29 datasets in the [published judge file](https://onlinejudge.u-aizu.ac.jp/problems/1283).

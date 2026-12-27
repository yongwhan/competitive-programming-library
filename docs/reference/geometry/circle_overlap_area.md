# Circle–circle overlap area

[Header source](../../../include/geometry/circle_overlap_area.hpp) · [All reference guides](../../headers.md)

Find the common area of two filled disks.

## API

- Call `cp::circle_overlap_area(a, b)` with two `cp::Circle` values with finite coordinates and nonnegative radii. It returns a `long double` area. Supply magnitudes for which intermediate differences, sums, and squared radii fit in `long double`.
- Disjoint disks, external tangency, and a zero radius give zero. Containment, internal tangency, and coincident circles give the area of the smaller disk.
- Time and extra space are both `O(1)`.

## Correctness sketch

When the boundaries cross, their common chord cuts the overlap into two circular segments. Use the triangle formed by the two centers and a chord endpoint to compute the half chord and its signed offsets from the centers. For a disk of radius `r` and half-angle `t`, its segment area is `r²(t - sin(2t)/2)`. A short Taylor expansion evaluates this difference for small angles without subtracting nearly equal values.

## Runnable example

```cpp
#include <iostream>

#include "geometry/circle_overlap_area.hpp"

int main() {
    std::cout << cp::circle_overlap_area({{0,0},1}, {{0,0},2}) << '\n';
}
```

```text
3.14159
```

## Contest edge cases

- Signed chord offsets support cases where one disk contributes a segment larger than a semicircle. Near tangency the computed area is subject to the rounding of the input radii and center distance.
- CI checks the [judge adapter](../../../examples/judges/aoj_circle_overlap_area.cpp) against all 40 published cases for [AOJ CGL_7_I](https://onlinejudge.u-aizu.ac.jp/problems/CGL_7_I). Local tests cover both tangencies, concentric disks, and a tiny overlap.

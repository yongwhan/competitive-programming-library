# Polygon union area

[Header source](../../../include/geometry/polygon_union_area.hpp) · [All reference guides](../../headers.md)

Measure the total area covered by a collection of simple polygons, including concave shapes.

## API

- Pass `cp::polygon_union_area(polygons)` a `std::vector<std::vector<cp::Point>>`. Each polygon has at least three vertices in counterclockwise order, is simple, has positive area, and has no zero-length edges or repeated closing vertex. Each integer coordinate lies in `[-10^9, 10^9]`.
- The result is a `long double`. An empty collection gives zero. Polygons may overlap, share edges, or coincide.
- For `E` input edges, worst-case time is `O(E² log E)` and auxiliary space is `O(E)`.

## Correctness sketch

Sweep the parameter of each directed edge and track coverage immediately to its right. Other edges crossing its supporting line enter or leave that coverage. An exposed edge interval contributes its scaled cross product to the signed union boundary integral. A same-direction shared interval is assigned to the first polygon in input order so it contributes once. Opposite directions cover the other edge's exterior side, so an internal shared boundary contributes zero.

## Runnable example

```cpp
#include <iostream>

#include "geometry/polygon_union_area.hpp"

int main() {
    std::cout << cp::polygon_union_area({
        {{0,0},{3,0},{3,2},{0,2}}, {{2,0},{5,0},{5,2},{2,2}}
    }) << '\n';
}
```

```text
10
```

## Contest edge cases

- Reverse clockwise input before calling. Holes can form in the union of solid polygons. The algorithm integrates their exposed boundaries automatically.
- The orientation predicates are exact within the integer coordinate bound. Edge parameters and the final area are floating point, so very close events can round together.
- The [Abstract Art adapter](../../../examples/judges/abstract_art.cpp) tests the exact booklet source on all 22 files in the [2017 ICPC ECNA problem archive](https://icpc-ecna.ysu.edu/PastResults/2017/problemset.html).

# Circumcircle

[Header source](../../../include/geometry/circumcircle.hpp) · [All reference guides](../../headers.md)

Compute the circle through three planar points.

## API

- Call `cp::circumcircle(a, b, c)` with three `cp::CirclePoint` values. It returns a `std::optional<cp::Circle>` with the center and radius in `long double`.
- A zero computed determinant returns `std::nullopt`, including repeated points. Either orientation is accepted.
- Time and extra space are both `O(1)`.

## Correctness sketch

Translate the first point to the origin. The center has equal squared distance to the origin and the other two points. Subtracting the squared-distance equations gives two linear equations in the center coordinates. Solve their 2-by-2 system, then translate the center back. The distance from the translated center to the origin gives the radius.

## Runnable example

```cpp
#include <iostream>

#include "geometry/circumcircle.hpp"

int main() {
    const auto circle = cp::circumcircle({0,0}, {4,0}, {0,3});
    std::cout << circle->center.x << ' ' << circle->center.y << ' ' << circle->radius << '\n';
}
```

```text
2 1.5 2.5
```

## Contest edge cases

- Use finite coordinates whose intermediate products fit in `long double`. Nearly collinear points can make the system ill-conditioned. Use an exact orientation predicate separately if a problem requires exact degeneracy classification.
- The circle is constrained to pass through all three vertices. An obtuse triangle has a smaller enclosing circle supported by its longest side.
- The [judge adapter](../../../examples/judges/aoj_circumcircle.cpp) checks the center and radius against all 32 published cases for [AOJ CGL_7_C](https://onlinejudge.u-aizu.ac.jp/problems/CGL_7_C).

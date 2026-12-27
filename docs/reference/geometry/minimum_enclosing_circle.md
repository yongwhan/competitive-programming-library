# Minimum enclosing circle

[Header source](../../../include/geometry/minimum_enclosing_circle.hpp) · [All reference guides](../../headers.md)

Find the smallest circle containing a set of integer points.

## API

- Call `cp::minimum_enclosing_circle(points, seed)` with `cp::Point` coordinates in `[-10^9, 10^9]`. The routine shuffles a copy of the input. Move the vector in if it is no longer needed.
- The returned `cp::EnclosingCircle` stores the number of defining points in `support`. A nonempty circle uses one, two, or three. For empty input, `support` is zero.
- Call `circle.side(p)` for exact classification. It returns `-1` inside, `0` on the circumference, and `1` outside. `circle.center()` and `circle.radius()` are approximate `long double` geometry. Empty input gives center `(0, 0)`, radius zero, and classifies every point as outside.

## Correctness sketch

Shuffle the points and add them incrementally. When a point falls outside the current circle, it must lie on the boundary of the new optimum. Scan the preceding points under that constraint. A second violation forces another boundary point, and a third determines the circumcircle. Two support points define a diameter, and a collinear input reduces to a diameter between the extremes. For three support points, an exact in-circle determinant decides membership. The center and radius are computed separately, with no floating-point tolerance in the predicates.

## Runnable example

```cpp
#include <iostream>

#include "geometry/minimum_enclosing_circle.hpp"

int main() {
    const auto c = cp::minimum_enclosing_circle({{-4, 0}, {4, 0}, {1, 1}});
    std::cout << c.radius() << '\n';
    std::cout << c.side({0, 4}) << ' ' << c.side({1, 1}) << '\n';
}
```

```text
4
0 -1
```

## Contest edge cases

- Expected time is `O(n)` under a random permutation, with an `O(n)` point buffer. Degenerate inputs with repeated points or all points collinear are allowed. A caller facing adversarial ordering can supply a fresh seed.
- The predicates use signed 128-bit integer arithmetic as supported by GCC and Clang. Keep coordinates within the stated bounds. Approximate center and radius can lose precision after conversion even while point classifications remain exact.
- The [Library Checker adapter](../../../examples/library-checker/minimum_enclosing_circle.cpp) reports every boundary point, including those outside the stored support set.

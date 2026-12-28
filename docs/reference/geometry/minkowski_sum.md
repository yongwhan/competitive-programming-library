# Minkowski sum

[Header source](../../../include/geometry/minkowski_sum.hpp) · [All reference guides](../../headers.md)

Construct the convex set of all sums `p + q` for points in two convex hulls.

## API

- Call `cp::minkowski_sum(a, b)` with two `std::vector<cp::Point>` hulls. A polygon must list its strict corners in counterclockwise order, with no repeated closing vertex or collinear intermediate vertices. A point or a segment with distinct endpoints is also valid.
- Coordinates must fit in `[-10^12, 10^12]`. The result uses exact integer coordinates and may extend beyond either input's range. Check the coordinate contract of any routine that consumes the result.
- The result starts at its lowest vertex, breaking ties by smallest x. Polygon output is counterclockwise, and an empty input gives an empty result. Time and extra space are `O(n+m)`.

## Correctness sketch

Start each boundary at its lowest and then leftmost vertex. Each cyclic edge sequence is now ordered by polar angle. Merge these sequences, advancing both cursors for edges with the same direction. At each step the sum of the two current vertices is the boundary vertex for the corresponding supporting direction.

## Runnable example

```cpp
#include <iostream>

#include "geometry/minkowski_sum.hpp"

int main() {
    const auto sum = cp::minkowski_sum({{0,0},{3,0}}, {{0,0},{0,2}});
    std::cout << sum.size() << '\n';
}
```

```text
4
```

## Contest edge cases

- Apply a convex hull routine first if given unordered points or collinear boundary samples. Reflect a polygon through the origin before adding it to construct a Minkowski difference.
- The [Codeforces 87E adapter](../../../examples/judges/codeforces_mogohu_rea.cpp) checks whether three cities can supply a given centroid. CI runs the published sample, four archived judge cases, and 38 generated cases from [Google DeepMind CodeContests](https://huggingface.co/datasets/deepmind/code_contests/tree/802411c3010cb00d1b05bad57ca77365a3c699d6). The [vendored records](../../../tests/fixtures/codeforces_mogohu_rea.codecontests.json) retain the original inputs and outputs under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/).

# Integer geometry

[All tracks](../practice-tracks.md) · [Choose an algorithm](../choose.md)

Use integer coordinates and exact predicates. Check the coordinate bound before choosing a numeric type.

## 1. Apply — Line segment intersection

**Submission** [`cses_segment_intersection`](../verification.md#cses-segment-intersection)

**Worked solution.** The segments from `(0,0)` to `(4,4)` and from `(0,4)` to `(4,0)` cross because each pair of endpoints straddles the other supporting line. Use [closed-segment predicates](../reference/geometry/segment_intersection.md) to include touches and collinear overlaps. When both endpoints are collinear, their coordinate bounds decide whether the segments overlap.

## 2. Choose — Point in polygon

**Submission** [`cses_point_in_polygon`](../verification.md#cses-point-in-polygon)

**Worked solution.** For each query, scan the polygon edges. First test whether the point lies on an edge. For all other points, cast a ray to the right and flip parity on each crossing. Count edges crossing the ray’s height with an inclusive lower endpoint and an exclusive upper endpoint. The [point location guide](../reference/geometry/polygon.md) implements the crossing check with an orientation determinant, avoiding floating-point division.

## 3. Combine — Closest pair

**Submission** [`closest_pair`](../verification.md#closest-pair)

**Worked solution.** Split the x-sorted points into halves, find the best distances recursively, then check possible cross-half pairs in a narrow strip in y order. The [closest-pair implementation](../reference/geometry/closest_pair.md) merges y-sorted halves in linear time per level. Compare squared distances and keep input indices. If two coordinates repeat, their squared distance is zero.

# Integer geometry

[All tracks](../practice-tracks.md) · [Choose an algorithm](../choose.md)

Use integer coordinates and exact predicates. Check the coordinate bound before choosing a numeric type.

**Prerequisite check.** Compute the orientation sign of (0,0), (3,0), (1,2) and explain how swapping the last two points changes it.

## 1. Apply — Line segment intersection

**Submission** [`cses_segment_intersection`](../verification.md#cses-segment-intersection)

<details>
<summary>Worked solution</summary>

The segments from `(0,0)` to `(4,4)` and from `(0,4)` to `(4,0)` cross because each pair of endpoints straddles the other supporting line. Use [closed-segment predicates](../reference/geometry/segment_intersection.md) to include touches and collinear overlaps. When both endpoints are collinear, their coordinate bounds decide whether the segments overlap.

</details>

## 2. Choose — Point in polygon

**Submission** [`cses_point_in_polygon`](../verification.md#cses-point-in-polygon)

<details>
<summary>Worked solution</summary>

For each query, scan the polygon edges. First test whether the point lies on an edge. For all other points, cast a ray to the right and flip parity on each crossing. Count edges crossing the ray’s height with an inclusive lower endpoint and an exclusive upper endpoint. The [point location guide](../reference/geometry/polygon.md) implements the crossing check with an orientation determinant, avoiding floating-point division.

</details>

## 3. Combine — Closest pair

**Submission** [`closest_pair`](../verification.md#closest-pair)

<details>
<summary>Worked solution</summary>

Split the x-sorted points into halves, find the best distances recursively, then check possible cross-half pairs in a narrow strip in y order. The [closest-pair implementation](../reference/geometry/closest_pair.md) merges y-sorted halves in linear time per level. Compare squared distances and keep input indices. If two coordinates repeat, their squared distance is zero.

</details>

### Transfer exercise

**Attempt.** Given a simple polygon and a point on the extension of a horizontal polygon edge, decide inside, outside, or boundary without floating-point arithmetic.

<details>
<summary>Model solution</summary>

Check collinearity and coordinate bounds together for boundary. Use a half-open ray-crossing convention so that a shared vertex can be counted once. An orientation of zero alone accepts points strictly beyond an endpoint.

</details>

### Transfer to another judge

**Attempt.** Use the coordinate and input limits to decide which pairs need explicit comparison. [Closest Pair Distance](https://onlinejudge.u-aizu.ac.jp/problems/CGL_5_A)

<details>
<summary>Model solution and verification</summary>

Sort by x. Keep an active set ordered by y and remove points whose horizontal distance exceeds the current best. Only candidates inside the resulting y window can improve the answer. Equal points make the answer zero. [Checked adapter](../verification.md#aoj-closest-points)

</details>

### Advanced transfer

**Attempt.** Express the set of all feasible points before deciding how to answer each query. [Mogohu-Rea Idol](https://codeforces.com/problemset/problem/87/E)

<details>
<summary>Model solution and verification</summary>

Multiply each query point by three and test membership in the Minkowski sum of the three convex polygons. Work with integer coordinates and widen the membership predicate for the summed coordinate bounds. [Checked adapter](../verification.md#codeforces-mogohu-rea)

</details>

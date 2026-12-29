# Sweep-line geometry

[All tracks](../practice-tracks.md) · [Choose an algorithm](../choose.md)

Sort events by x. Decide what the sweep state represents at an event coordinate before choosing how to break ties.

**Prerequisite check.** List the start, query, and end events for a vertical segment crossing a horizontal one at its right endpoint.

## 1. Apply — Orthogonal intersections

**Submission** [`cses_orthogonal_intersections`](../verification.md#cses-orthogonal-intersections)

<details>
<summary>Worked solution</summary>

Add each horizontal segment’s y when the sweep reaches its left endpoint. Remove it after processing queries at its right endpoint. A vertical segment asks how many active y coordinates lie between its two endpoints. The [orthogonal intersection counter](../reference/geometry/orthogonal_intersections.md) includes both endpoints and uses counts to preserve multiplicity.

</details>

## 2. Choose — Static rectangle sums

**Submission** [`rectangle_sum`](../verification.md#rectangle-sum)

<details>
<summary>Worked solution</summary>

Split every half-open query into an east x-prefix and a west x-prefix. The sweep adds a point only when its x is strictly smaller than the event coordinate. Query y with a half-open Fenwick interval. Subtract the west result from the east result to obtain the [weighted rectangle sum](../reference/geometry/static_rectangle_sum.md).

</details>

## 3. Combine — Union area

**Submission** [`area_of_union_of_rectangles`](../verification.md#area-of-union-of-rectangles)

<details>
<summary>Worked solution</summary>

The sweep advances in slabs of constant coverage. The [rectangle union helper](../reference/geometry/rectangle_union.md) stores cover counts on intervals between compressed y coordinates. Multiply the total covered y-length by slab width. Add and remove coverage by count so overlaps and duplicates contribute only once. The same state tracks the union perimeter by counting covered runs and processing starts before ends at a shared x.

</details>

### Transfer exercise

**Attempt.** Given axis-aligned rectangles, measure the length of their union boundary. Two rectangles can share an entire edge; count that seam correctly.

<details>
<summary>Model solution</summary>

Sweep x while tracking covered y length and the number of covered runs. Runs account for horizontal boundary over each x gap. Vertical boundary comes from changes in covered length, with starts before ends at a common x so shared seams cancel.

</details>

### Transfer to another judge

**Attempt.** Distinguish the amount of paint applied from the amount of canvas covered. [Abstract Art](https://open.kattis.com/problems/abstractart)

<details>
<summary>Model solution and verification</summary>

Sum individual polygon areas for paint. For covered area, integrate the exposed polygon boundary. Split edges at relevant intersections and discard subsegments that are interior to another polygon. [Checked adapter](../verification.md#abstract-art)

</details>

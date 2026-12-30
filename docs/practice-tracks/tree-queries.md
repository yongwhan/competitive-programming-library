# Tree queries

Use the same rooted tree for all three steps. Let 0 have children 1 and 2, and let 1 have child 3.

**Prerequisite check.** Root a three-vertex chain and distinguish the subtree of its middle vertex from the path between the ends.

## 1. Apply — Lowest Common Ancestor

**Submission** [`lca`](../verification.md#lca)

<details>
<summary>Worked solution</summary>

Build [binary lifting tables](../reference/trees/lowest_common_ancestor.md) from the parent array. For vertices 3 and 2, lift 3 one step to 1 to equalize depths. Vertices 1 and 2 then have common parent 0. The general query jumps both vertices upward by the largest powers of two that keep them distinct. Their parents coincide once no distinct jump remains.

Build in `O(n log n)` and answer in `O(log n)`. If lifting the deeper vertex makes the pair equal, return that vertex immediately.

</details>

## 2. Choose — Vertex Add Subtree Sum

**Submission** [`vertex_add_subtree_sum`](../verification.md#vertex-add-subtree-sum)

<details>
<summary>Worked solution</summary>

A subtree is contiguous in the [heavy-light traversal order](../reference/trees/heavy_light.md). Lay the values `[2, 4, 8, 16]` out in that order and use a [Fenwick tree](../reference/data-structures/fenwick_tree.md) for point additions and interval sums. The subtree of 1 initially sums to 20 because it contains 1 and 3. Adding 5 at vertex 3 changes the sum to 25. The traversal completes every descendant before moving outside its subtree, so one interval covers exactly the desired vertices.

Initialization with point adds takes `O(n log n)` and each operation takes `O(log n)`. Use the same vertex-to-position mapping for initialization and updates.

</details>

## 3. Combine — Vertex Add Path Sum

**Submission** [`vertex_add_path_sum`](../verification.md#vertex-add-path-sum)

<details>
<summary>Worked solution</summary>

Keep the Fenwick tree from the previous step. Split the path into heavy-light intervals and sum each one. The path from 3 to 2 visits `3, 1, 0, 2` and totals 30 from the initial values. When the endpoints have different chain heads, take the interval under the deeper head and move that endpoint above the head. The intervals partition the path, so the common ancestor is counted once.

A point add takes `O(log n)` and a path query takes `O(log² n)` because each light edge crossed reduces the subtree size by at least half when moving downward. A path from a vertex to itself contains that vertex’s value.

</details>

### Transfer exercise

**Attempt.** Given one static tree on 200,000 vertices, count unordered pairs whose distance is between two inclusive endpoints. Decide how to batch the work under the time limit and prove each valid pair is counted once. [CSES Fixed-Length Paths II](https://cses.fi/problemset/task/2081/)

<details>
<summary>Score your solution out of 3</summary>

- **1 point for the choice.** Split by a centroid and count paths crossing it from the depth frequencies of its active component. Subtract pairs contained in a single branch. Include depth zero for the centroid. [Centroid decomposition](../reference/trees/centroid_decomposition.md)
- **1 point for the constraints.** For an upper depth-sum bound (K), multiply each depth frequency by the count of eligible partner depths read from prefix sums. Remove self-pairs and divide by two. Compute the inclusive interval by differences of upper bounds. Depth tables have linear total length per decomposition level, giving `O(n log(n+1))` time.
- **1 point for the proof.** Each pair contributes at the first centroid where its vertices split into different branches or one is the centroid. Same-branch pairs are subtracted at every earlier level.

</details>

### Transfer to another judge

**Attempt.** Count connected selected sets containing each possible root. Do not assume the modulus is prime. [AtCoder Subtree](https://atcoder.jp/contests/dp/tasks/dp_v?lang=en)

<details>
<summary>Model solution and verification</summary>

The message sent across an edge is the count of connected sets containing the sender on its side of that edge. For every other neighbor, choose no vertices or one of the connected sets from that neighbor's message. Multiply those choices, then use prefix and suffix products to exclude each recipient without division. On a three-vertex path the counts are 3, 4, 3. Modulo four the middle count is zero, which illustrates why an inverse-based reroot can fail. [Checked adapter](../verification.md#atcoder-dp-subtree)

</details>

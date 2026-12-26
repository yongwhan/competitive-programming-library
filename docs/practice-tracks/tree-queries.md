# Tree queries

Use the same rooted tree for all three steps. Let 0 have children 1 and 2, and let 1 have child 3.

## 1. Apply — Lowest Common Ancestor

**Submission** [`lca`](../verification.md#lca)

**Worked solution.** Build [binary lifting tables](../reference/trees/lowest_common_ancestor.md) from the parent array. For vertices 3 and 2, lift 3 one step to 1 to equalize depths. Vertices 1 and 2 then have common parent 0. The general query jumps both vertices upward by the largest powers of two that keep them distinct. Their parents coincide once no distinct jump remains.

Build in `O(n log n)` and answer in `O(log n)`. If lifting the deeper vertex makes the pair equal, return that vertex immediately.

## 2. Choose — Vertex Add Subtree Sum

**Submission** [`vertex_add_subtree_sum`](../verification.md#vertex-add-subtree-sum)

**Worked solution.** A subtree is contiguous in the [heavy-light traversal order](../reference/trees/heavy_light.md). Lay the values `[2, 4, 8, 16]` out in that order and use a [Fenwick tree](../reference/data-structures/fenwick_tree.md) for point additions and interval sums. The subtree of 1 initially sums to 20 because it contains 1 and 3. Adding 5 at vertex 3 changes the sum to 25. The traversal completes every descendant before moving outside its subtree, so one interval covers exactly the desired vertices.

Initialization with point adds takes `O(n log n)` and each operation takes `O(log n)`. Use the same vertex-to-position mapping for initialization and updates.

## 3. Combine — Vertex Add Path Sum

**Submission** [`vertex_add_path_sum`](../verification.md#vertex-add-path-sum)

**Worked solution.** Keep the Fenwick tree from the previous step. Split the path into heavy-light intervals and sum each one. The path from 3 to 2 visits `3, 1, 0, 2` and totals 30 from the initial values. When the endpoints have different chain heads, take the interval under the deeper head and move that endpoint above the head. The intervals partition the path, so the common ancestor is counted once.

A point add takes `O(log n)` and a path query takes `O(log² n)` because each light edge crossed reduces the subtree size by at least half when moving downward. A path from a vertex to itself contains that vertex’s value.

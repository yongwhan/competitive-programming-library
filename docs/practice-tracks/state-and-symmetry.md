# Exploiting symmetry and repeated states

[All tracks](../practice-tracks.md) · [Learning paths](../learning-path.md)

Each problem replaces repeated work with a smaller state that can be transferred or reused.

**Prerequisite check.** List the possible final predecessors of a walk of fixed length and state how to count extensions.

## 1. Apply — Enumerate palindromes

**Submission** [`enumerate_palindromes`](../verification.md#enumerate-palindromes)

<details>
<summary>Worked solution</summary>

An expansion at each center would repeat comparisons inside a large palindrome. Mirror the next center into the already known rightmost palindrome and reuse its radius up to the boundary. Only expand past that radius. Use [palindrome radii](../reference/strings/palindrome_radii.md) and interleave the resulting odd and even lengths in the output.

</details>

## 2. Choose — Graph Paths I

**Submission** [`cses_graph_paths_i`](../verification.md#cses-graph-paths-i)

<details>
<summary>Worked solution</summary>

One step is a fixed linear transition between vertices. Create an adjacency matrix that counts directed edges, then [raise it to the requested path length](../reference/mathematics/modular_matrix.md). The entry from vertex 1 to vertex n sums products over every intermediate vertex sequence. A length of zero is represented by the identity.

</details>

## 3. Combine — Tree Distances II

**Submission** [`cses_tree_distances_ii`](../verification.md#cses-tree-distances-ii)

<details>
<summary>Worked solution</summary>

Each directed edge sends a count and a distance sum for the side it represents. Add the current vertex when finalizing a state, then increase the sum by the count when lifting the state across an edge. [Rerooting](../reference/trees/rerooting.md) combines all but a destination neighbor with prefix and suffix merges, so each edge message is computed once.

</details>

### Transfer exercise

**Attempt.** A directed graph has unit-length edges. Count closed walks of exactly k steps that start at any vertex. The graph can be dense and k can be 10^18.

<details>
<summary>Model solution</summary>

Power the adjacency matrix with modular arithmetic and sum the diagonal of the result. Entry (u,v) counts walks from u to v. At k=0 the identity counts one empty walk per start. Bound the cubic matrix dimension.

</details>

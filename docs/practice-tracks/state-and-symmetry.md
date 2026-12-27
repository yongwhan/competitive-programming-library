# Exploiting symmetry and repeated states

[All tracks](../practice-tracks.md) · [Learning paths](../learning-path.md)

Each problem replaces repeated work with a smaller state that can be transferred or reused.

## 1. Apply — Enumerate palindromes

**Submission** [`enumerate_palindromes`](../verification.md#enumerate-palindromes)

**Worked solution.** An expansion at each center would repeat comparisons inside a large palindrome. Mirror the next center into the already known rightmost palindrome and reuse its radius up to the boundary. Only expand past that radius. Use [palindrome radii](../reference/strings/palindrome_radii.md) and interleave the resulting odd and even lengths in the output.

## 2. Choose — Graph Paths I

**Submission** [`cses_graph_paths_i`](../verification.md#cses-graph-paths-i)

**Worked solution.** One step is a fixed linear transition between vertices. Create an adjacency matrix that counts directed edges, then [raise it to the requested path length](../reference/mathematics/modular_matrix.md). The entry from vertex 1 to vertex n sums products over every intermediate vertex sequence. A length of zero is represented by the identity.

## 3. Combine — Tree Distances II

**Submission** [`cses_tree_distances_ii`](../verification.md#cses-tree-distances-ii)

**Worked solution.** Each directed edge sends a count and a distance sum for the side it represents. Add the current vertex when finalizing a state, then increase the sum by the count when lifting the state across an edge. [Rerooting](../reference/trees/rerooting.md) combines all but a destination neighbor with prefix and suffix merges, so each edge message is computed once.

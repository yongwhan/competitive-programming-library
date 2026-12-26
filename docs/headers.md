# C++17 headers

Add `-Iinclude` when compiling. Public declarations live in `namespace cp`. Ranges are half-open and indices are zero-based.

| Area | Header | Complexity |
| --- | --- | --- |
| Data structures | [Disjoint set](../include/data-structures/disjoint_set.hpp) | Amortized near-constant union and find |
| Data structures | [Fenwick tree](../include/data-structures/fenwick_tree.hpp) | O(log n) update and range sum |
| Data structures | [Segment tree](../include/data-structures/segment_tree.hpp) | O(n) build, O(log n) update and ordered fold, assuming constant-time combination |
| Graphs | [Dijkstra shortest paths](../include/graphs/shortest_paths.hpp) | O(V + E log(E + 1)) with a binary heap |
| Graphs | [Dinic flow network](../include/graphs/flow_network.hpp) | O(V²E) worst case for general directed graphs |
| Strings | [Suffix array](../include/strings/suffix_array.hpp) | O(n log² n) time and O(n) extra space |
| Mathematics | [Binomial coefficient](../include/mathematics/binomial.hpp) | O(min(k, n − k) log n) worst-case time |
| Geometry | [Convex hull](../include/geometry/convex_hull.hpp) | O(n log n) time and O(n) extra space |
| Dynamic programming | [Longest common subsequence length](../include/dynamic-programming/longest_common_subsequence.hpp) | O(nm) time and O(min(n, m)) extra space |
| Numerical algorithms | [FFT convolution](../include/numerical-algorithms/convolution.hpp) | O(p log p) time and O(p) space, where p is the next power of two at least as long as the output |

## Contracts

- Fenwick partial sums and differences must fit in signed 64 bits. The segment tree requires an associative operation and a two-sided identity. It preserves operand order.
- Shortest paths use nonnegative 64-bit weights. An empty distance means the vertex has no representable distance from the source. A distance equal to `UINT64_MAX` is distinct from an empty result.
- Flow uses unsigned 64-bit capacities and returns additional flow up to the supplied limit. Keep the same terminals across calls. The blocking-flow search uses up to O(V) recursive stack frames. The [matching example](../examples/bipartite_matching.cpp) uses unit capacities.
- Suffix arrays compare unsigned bytes. UTF-8 input is ordered by its encoded bytes.
- A binomial result of zero means k exceeds n. An empty result means the coefficient would overflow.
- Convex hull accepts integer coordinates between −10⁹ and 10⁹, inclusive. Collinear edge points are omitted.
- FFT convolution is approximate. Finite, well-scaled input is appropriate when small rounding errors are acceptable.

The test runner checks both shipped examples, compares disjoint-set and Fenwick operations against simple reference models, compares flow to enumerated cuts on small graphs, verifies suffix order exhaustively for short binary strings, and compares FFT output with direct convolution.

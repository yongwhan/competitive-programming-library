# C++17 headers

Add `-Iinclude` when compiling. Public declarations live in `namespace cp`. Indices and string offsets start at zero. Ranges use the half-open convention `[begin, end)`. Invalid indices violate the API contract. See the [practice guide](practice.md) for worked examples and the [verification matrix](verification.md) for each header's tests and judge submissions.

| Area | Header | Complexity |
| --- | --- | --- |
| Data structures | [Disjoint set](../include/data-structures/disjoint_set.hpp) | Amortized near-constant union and find |
| Data structures | [Fenwick tree](../include/data-structures/fenwick_tree.hpp) | O(log n) update and range sum |
| Data structures | [Segment tree](../include/data-structures/segment_tree.hpp) | O(n) build, O(log n) update and ordered fold, assuming constant-time combination |
| Data structures | [Rollback disjoint set](../include/data-structures/rollback_disjoint_set.hpp) | O(log n) find and union, O(1) snapshot, O(k) undo of k successful unions |
| Data structures | [Sparse table](../include/data-structures/sparse_table.hpp) | O(n log n) build and space, O(1) query with a constant-time operation |
| Data structures | [Generic lazy segment tree](../include/data-structures/lazy_segment_tree.hpp) | O(n) build and space, O(log(n + 1)) range update, ordered range fold, and point replacement for constant-time operations |
| Data structures | [Range add and sum](../include/data-structures/range_add_sum.hpp) | O(n) build and space, O(log n) update and query |
| Graphs | [BFS, topological sort, SCC](../include/graphs/unweighted_graph.hpp) | O(V + E) time for each, O(V + E) additional space for SCC, O(V) for the other two |
| Graphs | [Minimum spanning forest](../include/graphs/minimum_spanning_forest.hpp) | O(V + E log(E + 1)) time, O(V + E) extra space |
| Graphs | [Biconnectivity](../include/graphs/biconnectivity.hpp) | O(V + E) time and space for vertex blocks, articulation points, bridges, and bridge-free components |
| Trees | [Heavy-light decomposition](../include/trees/heavy_light.hpp) | O(n) build and space, O(log(n + 1)) time and segments for paths, O(1) subtree interval |
| Trees | [Binary-lifting LCA](../include/trees/lowest_common_ancestor.hpp) | O(n log(n + 1)) build and space, O(log(n + 1)) ancestor, LCA and distance queries |
| Graphs | [Dijkstra shortest paths](../include/graphs/shortest_paths.hpp) | O(V + E log(E + 1)) with a binary heap |
| Graphs | [2-SAT](../include/graphs/two_sat.hpp) | O(V + C) time and space, where V is the number of variables and C is the number of clauses |
| Graphs | [Minimum-cost flow](../include/graphs/min_cost_flow.hpp) | O(V²(V + E) log(VC + 2)) worst-case time and O(V + E) space, where C bounds the absolute arc cost |
| Graphs | [Dinic flow network](../include/graphs/flow_network.hpp) | O(V²E) worst case for general directed graphs |
| Strings | [KMP, prefix function and Z-function](../include/strings/pattern_matching.hpp) | Linear in the length of the input strings |
| Strings | [Suffix array and adjacent LCPs](../include/strings/suffix_array.hpp) | O(n log² n) suffix array, O(n) LCPs, O(n) extra space |
| Mathematics | [Binomial coefficient](../include/mathematics/binomial.hpp) | O(min(k, n − k) log n) worst-case time |
| Geometry | [Convex hull](../include/geometry/convex_hull.hpp) | O(n log n) time and O(n) extra space |
| Dynamic programming | [Longest common subsequence length](../include/dynamic-programming/longest_common_subsequence.hpp) | O(nm) time and O(min(n, m)) extra space |
| Dynamic programming | [Longest increasing subsequence](../include/dynamic-programming/longest_increasing_subsequence.hpp) | O(n log(n + 1)) time and O(n) extra space |
| Numerical algorithms | [Exact modular convolution](../include/numerical-algorithms/modular_convolution.hpp) | O(p log p) time and O(p) space, where p is the next power of two at least as long as the output |
| Numerical algorithms | [FFT convolution](../include/numerical-algorithms/convolution.hpp) | O(p log p) time and O(p) space, where p is the next power of two at least as long as the output |

## Contracts

- Fenwick partial sums and differences must fit in signed 64 bits. The segment tree requires an associative operation and a two-sided identity. It preserves operand order.
- Rollback snapshots identify depths in the active history. Keep only snapshots from the current history. Failed unions leave the history unchanged.
- The lazy segment tree uses an associative value combiner and a two-sided identity. Mapping an action across a combined segment must give the same result as mapping each half and combining in order. The mapping receives the segment length. `compose(newer, older)` must apply `older` first, then `newer`. Empty ranges fold to the identity, and `fold` can propagate pending actions. `all_fold` reads the complete aggregate in O(1).
- Sparse table queries require a nonempty range and an associative, idempotent operation such as minimum. The lazy range-add tree accepts empty ranges. Signed 64-bit node sums, returned sums, pending deltas, and delta-times-length products must fit.
- BFS returns disengaged distances for unreachable vertices. Topological sort returns a disengaged result on cycles, including self-loops. SCC components are numbered in topological order. Kruskal handles parallel edges and disconnected graphs, skips self-loops, and returns input edge indices. Sum the selected weights in a type suited to the problem.
- Biconnectivity accepts a disconnected undirected graph via a list of endpoint pairs. The bridge flags follow the original edge order, including distinct parallel edges. Self-loops have no effect and their bridge flags are false. Singleton vertices appear in both kinds of components. Articulation vertices can occur in multiple vertex blocks. Edge components partition the vertices after removing all bridges.
- Heavy-light decomposition requires a nonempty rooted undirected tree. `subtree(v)` returns the interval of vertex positions including `v`. Each `path(a, b)` segment is half-open and the segments follow the path from `a` to `b`. Traverse a segment backwards when its `reversed` flag is set. Use `for_each_path_segment` to visit the same ranges without allocating a vector. In edge mode, store an edge at the position of its child. The LCA position is omitted, so a path from a vertex to itself contains zero edges. LCA takes O(log(n + 1)) time.
- LCA accepts a nonempty connected undirected tree and a root. An ancestor query beyond the root returns a disengaged result. Distances count edges.
- Shortest paths use nonnegative 64-bit weights. An empty distance means the vertex has no representable distance from the source. A distance equal to `UINT64_MAX` is distinct from an empty result.
- 2-SAT uses zero-based variables. A literal is true when its variable equals the literal's Boolean value. Use `!` for negation and `force` for a unit clause. Each call to `solve` returns an assignment or a disengaged result when the formula is contradictory.
- Minimum-cost flow accepts signed 64-bit integral supplies and bounds. Supply is net outgoing flow, so demand is negative. Parallel arcs and self-loops are allowed. The result gives arc flows in insertion order and vertex potentials certifying optimality. A disengaged result means the constraints are infeasible. Each solve starts fresh, including calls to `send_exact`. Internal arithmetic raises `std::overflow_error` if a scaled cost, balance, or price calculation exceeds its range. Choose a `total_cost<T>` type that can represent every signed product and partial sum. The Library Checker adapter uses the GCC/Clang 128-bit integer extension for that judge's objective; the header uses standard C++17.
- Flow uses unsigned 64-bit capacities and returns additional flow up to the supplied limit. Keep the same terminals across calls. The blocking-flow search uses O(V) heap space. After exhausting all augmenting paths, the vertices reachable from the source in the residual network give the source side of a minimum cut. If a call stops at its flow limit, check whether the sink is still reachable. The [matching example](../examples/bipartite_matching.cpp) uses unit capacities.
- String algorithms work on bytes. The empty KMP pattern matches every boundary, including the end of the text. The Z-function uses `z[0] == 0`. Suffix arrays compare unsigned bytes. Pass the suffix array of the same text to `longest_common_prefixes`.
- LIS returns indices in input order for one strictly increasing longest subsequence. A caller-supplied comparator must be a strict weak ordering.
- A binomial result of zero means k exceeds n. An empty result means the coefficient would overflow.
- Convex hull accepts integer coordinates between −10⁹ and 10⁹, inclusive. Collinear edge points are omitted.
- Exact modular convolution takes unsigned 32-bit coefficients and a positive 32-bit modulus. It reduces coefficients before multiplying, returns canonical residues, and returns an empty vector if either input is empty. A nonempty product can have at most 2²³ coefficients. It rejects a zero modulus with `std::invalid_argument` and an oversized product with `std::length_error`. Represent negative coefficients by their nonnegative residues, such as `modulus - 1` for −1.
- FFT convolution is approximate. Finite, well-scaled input is appropriate when small rounding errors are acceptable.

Run `tests/run.sh` with Python 3 and a C++17 compiler to check header self-containment, randomized and exhaustive reference comparisons, runnable examples, and independent compilation of bundled submissions. Set `SANITIZE=1 CXX=clang++` for AddressSanitizer and UndefinedBehaviorSanitizer.

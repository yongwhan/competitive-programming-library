# Choose an algorithm

Use the operations and constraints in the statement to choose a header. Follow the reference for index conventions, overflow requirements, examples, and judge coverage.

[Compare algorithms with overlapping uses](compare.md) for constraint thresholds and counterexamples.

## Defaults for common problems

| Before you copy | Start with | Change course when |
| --- | --- | --- |
| Array update and range query | [Fenwick tree](reference/data-structures/fenwick_tree.md) for point increments and sums. [Segment tree](reference/data-structures/segment_tree.md) for point replacement and an associative fold. | One update touches an interval. Choose [range add and sum](reference/data-structures/range_add_sum.md) for that exact operation, [lazy propagation](reference/data-structures/lazy_segment_tree.md) for composable actions, or [persistent lazy propagation](reference/data-structures/persistent_lazy_segment_tree.md) when an old version must remain queryable. |
| Flow, matching, or assignment | [Flow network](reference/graphs/flow_network.md) for throughput or a cut. [Hopcroft–Karp](reference/graphs/hopcroft_karp.md) for the maximum number of disjoint pairs in a known bipartition. | Complete cost matrices use [Hungarian assignment](reference/graphs/hungarian_assignment.md). A sparse cost network uses [successive shortest paths](reference/graphs/min_cost_max_flow.md) for source-to-sink flow, or [minimum-cost b-flow](reference/graphs/min_cost_flow.md) when arcs have lower bounds or vertices have prescribed balances. |
| Query a fixed rooted tree | [Binary lifting](reference/trees/lowest_common_ancestor.md) for ancestors and jumps. [Heavy-path layout](reference/trees/heavy_path_layout.md) for subtree intervals or commutative path folds. | Function composition and other directional folds need [ordered heavy-light segments](reference/trees/heavy_light.md). Online link and cut operations need a [link-cut tree](reference/trees/link_cut_tree.md). |
| Index a fixed string | [Suffix array](reference/strings/suffix_array.md) for sorted suffixes and substring order. [Suffix automaton](reference/strings/suffix_automaton.md) for repeated occurrence-count queries on lowercase text. | A single pattern needs only [KMP](reference/strings/pattern_matching.md). A whole pattern dictionary against one scan favors [Aho–Corasick](reference/strings/aho_corasick.md). |

## Array and sequence queries

| Operations | Choose | Check before coding |
| --- | --- | --- |
| Static minimum or its leftmost index under a tight space bound | [Linear-space RMQ](reference/data-structures/static_range_minimum.md) | Queries are nonempty. Equal minima choose the earlier index. |
| Static minimum, maximum, or GCD | [Sparse table](reference/data-structures/sparse_table.md) | Overlapping blocks need an idempotent operation. |
| Static associative fold, including a noncommutative operation | [Disjoint sparse table](reference/data-structures/disjoint_sparse_table.md) | Budget `O(n log n)` memory. For sums alone, a prefix sum takes linear space. |
| Static kth smallest, frequency, or count below a value | [Wavelet matrix](reference/data-structures/wavelet_matrix.md) | Selection counts duplicates and uses a zero-based rank. |
| Offline range statistics with cheap single-index updates, such as distinct values or inversions | [Mo’s algorithm](reference/data-structures/mo_algorithm.md) | Keep separate left and right callbacks when order matters. |
| Point add and range sum | [Fenwick tree](reference/data-structures/fenwick_tree.md) | Convert inclusive input ranges to half-open ranges. |
| Dynamic rank selection from frequencies on fixed keys | [Fenwick tree](reference/data-structures/fenwick_tree.md) | Keep every point frequency nonnegative. |
| Whole-window minimum, GCD, or function composition with FIFO updates | [Aggregate queue](reference/data-structures/aggregate_queue.md) | Supply an associative combine in front-to-back order. |
| Aggregate across a window with updates at either end | [Aggregate deque](reference/data-structures/aggregate_deque.md) | A pop can rebuild both stacks. |
| Point replacement and ordered associative range fold | [Segment tree](reference/data-structures/segment_tree.md) | Supply the identity and preserve operand order. |
| First failure of a monotone predicate on a growing range | [Segment tree](reference/data-structures/segment_tree.md) or [lazy segment tree](reference/data-structures/lazy_segment_tree.md) | The predicate must accept the identity and stay false after extending a failing range. |
| Range add and range sum | [Range add and sum](reference/data-structures/range_add_sum.md) | Choose a numeric type that can hold the full range sum. |
| Range affine or other composable updates | [Lazy segment tree](reference/data-structures/lazy_segment_tree.md) | Confirm the order of tag composition using two noncommuting updates. |
| Cap or floor each value, add a constant, and take a range sum | [Segment tree beats](reference/data-structures/segment_tree_beats.md) | Clamp updates have an amortized bound. Check 64-bit intermediate sums. |
| Branching versions with range updates, copies, or folds | [Persistent lazy segment tree](reference/data-structures/persistent_lazy_segment_tree.md) | Keep each root handle and budget memory for all edited versions. |
| Sequence insertion, deletion, or reversal with aggregates | [Implicit treap](reference/data-structures/implicit_treap.md) | Indices refer to the current sequence order. |

## Graph and tree queries

| Operations | Choose | Check before coding |
| --- | --- | --- |
| Follow a fixed successor, find first visit time, or count distinct vertices before a repeat | [Functional graph](reference/graphs/functional_graph.md) | Each vertex has exactly one successor. Accepts 64-bit step counts. |
| Connectivity with edge insertions only | [Disjoint set](reference/data-structures/disjoint_set.md) | Representatives may change after a union. |
| Connectivity with edge insertions and deletions | [Offline dynamic connectivity](reference/graphs/offline_dynamic_connectivity.md) | Collect all edge lifetimes first. For an online dynamic forest, use a link-cut tree. |
| Connectivity across versions that form a tree | [Rollback disjoint set](reference/data-structures/rollback_disjoint_set.md) | Snapshot on entry to a version and restore on exit. |
| Minimum-cost directed spanning tree from one root | [Directed arborescence](reference/graphs/directed_arborescence.md) | Root reachability is required. Bound reduced weights as well as final cost. |
| Shortest path with unit edge costs | [BFS](reference/graphs/unweighted_graph.md) | Handle unreachable vertices before reconstructing paths. |
| Shortest path when moving is free or costs one | [0–1 BFS](reference/graphs/zero_one_bfs.md) | Generate grid moves on demand. |
| Shortest path with nonnegative weights | [Dijkstra](reference/graphs/shortest_paths.md) | Check the distance type, sentinel, and upper bound on path sums. |
| Shortest path in a DAG with signed weights | [Topological relaxation](reference/graphs/dag_shortest_paths.md) | A cycle invalidates the topological order. Check intermediate sums. |
| Earliest arrival from several sources with unit edge costs | [Multi-source BFS](reference/graphs/unweighted_graph.md) | Seed all sources at distance zero. On a grid, emit only legal moves. |
| Feasibility of differences bounded by constants | [Difference constraints](reference/graphs/bellman_ford.md) | For `x[v] - x[u] <= w`, add `u → v` with weight `w`. |
| Many shortest-distance queries on a small graph | [Floyd–Warshall](reference/graphs/floyd_warshall.md) | Budget cubic time and quadratic memory. For sparse graphs with few sources, use a single-source algorithm per distinct source. |
| Assign adjacent vertices different teams | [Bipartite two-coloring](reference/graphs/bipartite_coloring.md) | Visits all components and detects odd cycles. |
| Shortest path with negative edges | [Bellman–Ford](reference/graphs/bellman_ford.md) | Check the reachable negative-cycle result and the `O(VE + V)` bound. |
| Inorder tree where each subtree root is its array minimum | [Cartesian tree](reference/trees/cartesian_tree.md) | A sorted array creates a chain. |
| Ancestor, LCA, or unweighted distance in a fixed tree | [Binary-lifting LCA](reference/trees/lowest_common_ancestor.md) | Choose a root consistent with the query. |
| Path or subtree aggregates in a fixed tree | [Heavy-light decomposition](reference/trees/heavy_light.md) | For noncommutative folds, preserve the direction of each path segment. |
| Compress the subtree joining a few marked vertices | [Virtual tree](reference/trees/virtual_tree.md) | Preprocess once. Include the original root if the query requires it. |
| Compute a tree DP answer for every root | [Tree rerooting](reference/trees/rerooting.md) | Identify what passes across an edge and how to exclude one neighbor. |
| Point updates and sums over a distance band on a fixed tree | [Tree distance sums](reference/trees/tree_distance_sums.md) | Use half-open bounds and include distance zero to count the query vertex. |
| Online links and cuts in a forest | [Link-cut tree](reference/trees/link_cut_tree.md) | A link must preserve the forest invariant. |

## String queries

| Operations | Choose | Check before coding |
| --- | --- | --- |
| All occurrences of a single pattern | [KMP](reference/strings/pattern_matching.md) | Check how the API reports overlapping and empty patterns. |
| Length of the match between a suffix and the whole string | [Z-function](reference/strings/pattern_matching.md) | Confirm the first entry convention before using it in a formula. |
| Occurrence counts for many lowercase patterns | [Aho–Corasick](reference/strings/aho_corasick.md) | Check the character alphabet. |
| Query many patterns against one indexed text | [Suffix automaton](reference/strings/suffix_automaton.md) | Counts overlaps. Check the lowercase alphabet and per-state memory. |
| Longest palindrome around each center | [Palindrome radii](reference/strings/palindrome_radii.md) | Odd centers sit on bytes. Even centers sit immediately before bytes. |
| Distinct palindromes in a growing string, or total occurrences by palindrome | [Palindromic tree](reference/strings/palindromic_tree.md) | Use the append result for per-prefix counts and one final snapshot for frequencies. |
| Canonical start of a cyclic string | [Minimum cyclic rotation](reference/strings/minimum_rotation.md) | Equivalent rotations choose the first offset. |
| Sorted suffixes or number of distinct substrings | [Suffix array and adjacent LCPs](reference/strings/suffix_array.md) | For distinct substrings, subtract the sum of adjacent LCPs from `n(n+1)/2` using a wide integer. |

## Geometry, arithmetic, and dynamic programming

| Operations | Choose | Check before coding |
| --- | --- | --- |
| Point on segment or two closed segments intersect | [Segment predicates](reference/geometry/segment_intersection.md) | Include endpoint touches, point segments, and collinear overlap. |
| Signed area or inside/boundary/outside | [Polygon](reference/geometry/polygon.md) | Use a simple polygon. Vertices may be clockwise or counterclockwise. |
| Find the closest two original points | [Closest pair](reference/geometry/closest_pair.md) | Compare squared distances and preserve duplicate input indices. |
| Connect points at minimum total Manhattan distance | [Manhattan minimum spanning tree](reference/geometry/manhattan_spanning_tree.md) | Keep input IDs and duplicate positions. The complete graph is too large to construct. |
| Find the furthest two original points | [Rotating calipers](reference/geometry/furthest_pair.md) | The convex hull contains a diameter pair. Treat equal-distance pairs as ties. |
| Many bounded primality and divisor queries | [Prime sieve](reference/mathematics/prime_sieve.md) | Table space is proportional to the largest queried value. |
| Repeated fixed transitions and exact-length walk counts | [Modular matrix power](reference/mathematics/modular_matrix.md) | Ensure the cubic dimension cost fits. |
| Many combinations modulo the same prime | [Prime binomial](reference/mathematics/prime_binomial.md) | A large prime does not require a large table when all n are small. |
| Minimum insertions, deletions, and substitutions | [Edit distance](reference/dynamic-programming/edit_distance.md) | Time scales with the product of the string lengths. |
| Maximize value with single-use items or minimize coins of an exact sum | [Knapsack and minimum coins](reference/dynamic-programming/knapsack.md) | Single-use updates go down the capacities. Reusable coin updates go up the sums. |
| Count routes visiting every vertex exactly once | [Hamiltonian path counts](reference/dynamic-programming/hamiltonian_paths.md) | Time and memory grow exponentially with the number of intermediate vertices. |
| Weighted pairs grouped by bitwise AND, OR, or XOR | [Bitwise convolution](reference/numerical-algorithms/bitwise_convolution.md) | Use equal power-of-two lengths and an odd modulus for XOR. |
| Weighted splits of each mask into two disjoint subsets | [Subset convolution](reference/numerical-algorithms/subset_convolution.md) | The rank tables use space proportional to bits times masks. |
| Invert, exponentiate, or take powers, square roots, or logarithms of a generating function | [Formal power series](reference/numerical-algorithms/formal_power_series.md) | Coefficients are modulo 998244353. Check the constant coefficient for inverse, log, and exp. |
| Substitute one generating function into another, or undo substitution | [Formal series composition and reversion](reference/numerical-algorithms/formal_series_composition.md) | A zero inner constant makes truncation valid. A nonzero linear term permits reversion. |
| Translate a finite polynomial or divide with remainder | [Polynomial shift and division](reference/numerical-algorithms/polynomial_arithmetic.md) | Shift preserves the coefficient count. Division trims both outputs. |
| Evaluate one polynomial at many points modulo 998244353 | [Polynomial multipoint evaluation](reference/numerical-algorithms/multipoint_evaluation.md) | Coefficients are in ascending degree order. Points may repeat. |

## Sweep lines

| Operations | Choose | Check before coding |
| --- | --- | --- |
| Count crossing pairs of horizontal and vertical segments | [Orthogonal intersections](reference/geometry/orthogonal_intersections.md) | Starts precede queries, which precede ends at a shared x. |
| Measure area or outer and hole boundaries of rectangle unions | [Rectangle union](reference/geometry/rectangle_union.md) | Sort starts before ends at a shared x to cancel internal seams. |
| Sum fixed point weights over many rectangles | [Static rectangle sums](reference/geometry/static_rectangle_sum.md) | Both dimensions are half-open. For updates, use a [2D Fenwick tree](reference/data-structures/fenwick_tree_2d.md). |

## Advanced DP transitions

| Recurrence | Choose | Verify first |
| --- | --- | --- |
| Split a prefix into exactly k contiguous groups | [Divide-and-conquer partition DP](reference/dynamic-programming/divide_conquer_dp.md) | Prove nondecreasing leftmost split positions within each layer. |
| Repeatedly split intervals, paying one cost per parent | [Knuth optimization](reference/dynamic-programming/knuth_optimization.md) | Prove the two neighboring optimum bounds and budget a quadratic table. |
| Minimize an affine score over prior states | [Li Chao tree](reference/data-structures/li_chao_tree.md) | Register query coordinates up front and bound products as well as final values. |
| Combine two cost sequences over every split of an index | [Convex min-plus convolution](reference/dynamic-programming/min_plus_convolution.md) | Put the discrete convex operand first. |

[Full header index](headers.md) · [Practice tracks](practice-tracks.md) · [Submission catalog](verification.md)

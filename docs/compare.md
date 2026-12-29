# Compare algorithms by constraint

Start with the operations and bounds from the problem. For runnable examples and exact contracts, follow the header links.

## Shortest paths

| Input shape | Choose | Bounds and failure case |
| --- | --- | --- |
| All edges have the same cost | [BFS](reference/graphs/unweighted_graph.md) | O(V+E) time and O(V) working space. A direct edge with weight 9 loses to two edges of weight 1 if weights differ. |
| Every cost is zero or one | [0–1 BFS](reference/graphs/zero_one_bfs.md) | O(V+E). Emit neighbors on demand on a grid. Treat the unreachable sentinel as a separate result. |
| Nonnegative arbitrary costs | [Dijkstra](reference/graphs/shortest_paths.md) | Heap work is O(E log(E+1)). Distances and all shortest-path sums must fit the unsigned result type. |
| Many arbitrary source and target pairs on a small graph | [Floyd–Warshall](reference/graphs/floyd_warshall.md) | O(V³ + E) preprocessing, O(V²) space and O(1) queries. Check for pair-specific negative cycles. |
| Negative costs or reachable negative cycles | [Bellman–Ford](reference/graphs/bellman_ford.md) | O(VE+V). A graph with 200,000 vertices and edges can make full relaxation too slow. Check if the graph is a DAG before choosing. |

## Matching and assignment

| Objective and graph | Choose | Constraint that changes the choice |
| --- | --- | --- |
| Match as many disjoint pairs as possible between two known sides | [Hopcroft–Karp](reference/graphs/hopcroft_karp.md) | Represent each edge once, from left to right. Each side has its own index range. |
| Cover every edge by selecting as few vertices as possible in a bipartite graph | [Minimum bipartite vertex cover](reference/graphs/hopcroft_karp.md) | The answer has one vertex per edge of a maximum matching. The alternating reachability pass chooses which endpoints. |
| Match as many disjoint pairs as possible in an undirected graph with odd cycles | [Blossom matching](reference/graphs/blossom_matching.md) | Add both directions to the adjacency list. Budget cubic time on a simple graph. |
| Assign every row to a different column in a complete cost matrix | [Hungarian assignment](reference/graphs/hungarian_assignment.md) | N workers and M jobs require M ≥ N. The batch cost is O(N²M). |
| Match through sparse allowed pairs with capacities or costs | [Min-cost max-flow](reference/graphs/min_cost_max_flow.md) | Compare the returned flow with the demanded cardinality before using the cost. |
| Maximize total edge weight in a general graph | [General weighted matching](reference/graphs/general_weighted_matching.md) | Cardinality and total weight are different objectives. One edge of weight 3 beats two edges of weight 1. |

A matching returns pairs. A flow can also certify a minimum cut, split capacity among multiple routes, or enforce prescribed balances.

| Required result | Choose | Checked problem |
| --- | --- | --- |
| Maximum number of pairs and their endpoints | [Hopcroft–Karp](reference/graphs/hopcroft_karp.md). Use two vertex partitions and one unit per endpoint. | [Bipartite Matching](verification.md#bipartitematching) |
| Assign every row a distinct column at minimum total cost | [Hungarian assignment](reference/graphs/hungarian_assignment.md). O(N²M) time and O(N+M) auxiliary space for N rows and M columns. | [Assignment](verification.md#assignment) |
| Minimum number of physical links to remove | [Maximum flow and residual reachability](reference/graphs/flow_network.md). Give each removable link unit capacity and recover crossing links from the source side. | [Police Chase](verification.md#police-chase) |
| Costed shipment with lower bounds or required supply and demand | [Minimum-cost b-flow](reference/graphs/min_cost_flow.md). Check feasibility after accounting for every lower bound. | [Minimum Cost b-flow](verification.md#min-cost-b-flow) |

## Static ranges

| Operation | Choose | Bounds and failure case |
| --- | --- | --- |
| Range sum | Prefix sums | O(n) storage, O(1) query. Check that intermediate prefixes fit the chosen type. |
| Minimum, maximum, or its earliest index | [Linear-space RMQ](reference/data-structures/static_range_minimum.md) | O(n) build and storage, O(1) query. Every interval must be nonempty. |
| GCD, bitwise OR, or another idempotent fold | [Sparse table](reference/data-structures/sparse_table.md) | O(n log n) storage, O(1) query. A sum over overlapping blocks counts shared values twice. |
| Associative order-sensitive fold | [Disjoint sparse table](reference/data-structures/disjoint_sparse_table.md) | O(n log n) storage, O(1) query. Reverse the operand order in a function-composition example to check your comparator convention. |
| Range rank and frequency | [Wavelet matrix](reference/data-structures/wavelet_matrix.md) | Logarithmic in the number of distinct values per query. Range endpoints and the requested rank are zero-based. |

## Mutable ranges and versions

| Update model | Choose | Space and contract | Checked problem |
| --- | --- | --- | --- |
| Fixed array with range assignments, additions, or affine actions | [Lazy segment tree](reference/data-structures/lazy_segment_tree.md) | O(n) storage. Each action maps directly to an aggregate and composes in chronological order. | [Range Affine Range Sum](verification.md#range-affine-range-sum) |
| Fixed indices with branching histories and range copies | [Persistent lazy segment tree](reference/data-structures/persistent_lazy_segment_tree.md) | O(n + q log(n+1)) storage after q updates or copies. Keep root handles for versions that must remain queryable. | [Persistent Range Affine Range Sum](verification.md#persistent-range-affine-range-sum) |
| Clamp values and also query sums | [Segment tree beats](reference/data-structures/segment_tree_beats.md) | O(n) storage. Sum alone cannot absorb a clamp. The tree descends where several distinct values would change, so use the sequence bound. | [Range Chmin Chmax Add Range Sum](verification.md#range-chmin-chmax-add-range-sum) |
| Insertions, removals, or reversals change positions | [Implicit treap](reference/data-structures/implicit_treap.md) | O(n) node storage for one sequence, with expected logarithmic edits and folds. Randomized priorities govern height. | [Dynamic Sequence Range Affine Range Sum](verification.md#dynamic-sequence-range-affine-range-sum) |

## Tree queries

| Required operation | Choose | Time and space | Checked problem |
| --- | --- | --- | --- |
| Ancestors or jumps on a fixed tree | [Binary-lifting LCA](reference/trees/lowest_common_ancestor.md) | O(n log(n+1)) preprocessing and storage, and O(log(n+1)) per query. Establish the root first. | [Lowest Common Ancestor](verification.md#lca) |
| Aggregate over a fixed rooted subtree | [Heavy-light layout](reference/trees/heavy_light.md) with a range structure | One interval per subtree and O(n) layout storage. A point update or subtree sum takes O(log(n+1)) with a Fenwick tree. | [Vertex Add Subtree Sum](verification.md#vertex-add-subtree-sum) |
| Aggregate over an ordered path in a fixed tree | [Heavy-light layout](reference/trees/heavy_light.md) with ordered segment tree folds | O(log(n+1)) intervals per path. A logarithmic range query on each yields O(log²(n+1)) time. Reverse segments traversed upward. | [Vertex Set Path Composite](verification.md#vertex-set-path-composite) |
| Link and cut edges online, then query paths | [Link-cut tree](reference/trees/link_cut_tree.md) | O(n) storage and amortized O(log(n+1)) operations. Check connectivity after cuts. | [Dynamic Tree Vertex Add Path Sum](verification.md#dynamic-tree-vertex-add-path-sum) |
| Update weights and sum within a distance band on a fixed tree | [Centroid distance sums](reference/trees/tree_distance_sums.md) | O(n log(n+1)) storage and O(log²(n+1)) operations. A distance band can cross many subtree intervals. | [Vertex Add Range Contour Sum on Tree](verification.md#vertex-add-range-contour-sum-on-tree) |

## Changing ranks and windows

| Update pattern | Choose | Bounds and failure case |
| --- | --- | --- |
| Fixed or compressed keys with changing frequencies | [Fenwick rank selection](reference/data-structures/fenwick_tree.md) | O(log n) queries. A negative point frequency breaks the monotone prefix-count invariant. |
| New arbitrary ordered keys arrive online | [Splay tree](reference/data-structures/splay_tree.md) | Amortized O(log n) for insertion and rank. Check duplicate-key policy and add an explicit occurrence ID for a multiset. |
| Values enter one end and leave the other | [Aggregate queue](reference/data-structures/aggregate_queue.md) | Amortized O(1) end updates and constant-time fold for constant-time combines. Preserve front-to-back composition. |
| Values enter or leave either end | [Aggregate deque](reference/data-structures/aggregate_deque.md) | Same amortized bounds. A rebuild can make one pop linear. Use an [implicit treap](reference/data-structures/implicit_treap.md) when updates also target interior indices. |

## String lookups

| Query family | Choose | Bounds and failure case |
| --- | --- | --- |
| One pattern or one prefix calculation | [KMP or Z](reference/strings/pattern_matching.md) | Linear. Verify overlaps and the empty-input convention. |
| One scan against many fixed patterns | [Aho–Corasick](reference/strings/aho_corasick.md) | Linear in the scan plus the trie-state count after construction. Check the alphabet before indexing a transition. |
| Many patterns against one fixed text | [Suffix automaton](reference/strings/suffix_automaton.md) | O(n) build for the documented alphabet and O(pattern length) query. If space is tight, budget for all states and transitions. |
| Suffix ranks, LCP, or substring ordering | [Suffix array](reference/strings/suffix_array.md) | O(n log n) build. Adjacent LCP is a different order from original offsets. Add RMQ for nonadjacent LCP queries. |
| Canonical representative under rotation | [Minimum rotation](reference/strings/minimum_rotation.md) | O(n) time and O(1) auxiliary space. A periodic string can have several equivalent starts. Use the earliest offset. |


## Polynomial and series operations

| What the problem asks for | Choose | Constraint that changes the choice |
| --- | --- | --- |
| Evaluate at a list of inputs | [Multipoint evaluation](reference/numerical-algorithms/multipoint_evaluation.md) | The result is a list of values, one per input. |
| Find coefficients after translating the variable by a constant | [Taylor shift](reference/numerical-algorithms/polynomial_arithmetic.md) | Preserve the full outer polynomial until after the shift. A nonzero translation can move terms into low degrees. |
| Substitute a series with zero constant and keep a prefix | [Series composition](reference/numerical-algorithms/formal_series_composition.md) | The zero constant lets you discard higher outer coefficients. Shift a finite outer polynomial first if the inner constant is nonzero. |
| Find a series that multiplies with the input to give one | [Series reciprocal](reference/numerical-algorithms/formal_power_series.md) | The input needs a nonzero constant coefficient. |
| Find a series that composes with the input to give x | [Series reversion](reference/numerical-algorithms/formal_series_composition.md) | The constant must be zero and the linear coefficient must be nonzero. |
| Divide two finite polynomials and retain the remainder | [Polynomial divmod](reference/numerical-algorithms/polynomial_arithmetic.md) | The divisor must be nonzero, and the remainder degree is below the divisor degree. |

[Algorithm selection guide](choose.md) · [Practice tracks](practice-tracks.md)

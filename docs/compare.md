# Compare algorithms by constraint

Start with the operations and bounds from the problem. For runnable examples and exact contracts, follow the header links.

## Shortest paths

| Input shape | Choose | Bounds and failure case |
| --- | --- | --- |
| All edges have the same cost | [BFS](reference/graphs/unweighted_graph.md) | O(V+E) time and O(V) working space. A direct edge with weight 9 loses to two edges of weight 1 if weights differ. |
| Every cost is zero or one | [0–1 BFS](reference/graphs/zero_one_bfs.md) | O(V+E). Emit neighbors on demand on a grid. Treat the unreachable sentinel as a separate result. |
| Nonnegative arbitrary costs | [Dijkstra](reference/graphs/shortest_paths.md) | Heap work is O(E log(E+1)). Distances and all shortest-path sums must fit the unsigned result type. |
| Negative costs or reachable negative cycles | [Bellman–Ford](reference/graphs/bellman_ford.md) | O(VE+V). A graph with 200,000 vertices and edges can make full relaxation too slow. Check if the graph is a DAG before choosing. |

## Static ranges

| Operation | Choose | Bounds and failure case |
| --- | --- | --- |
| Range sum | Prefix sums | O(n) storage, O(1) query. Check that intermediate prefixes fit the chosen type. |
| Minimum, maximum, or its earliest index | [Linear-space RMQ](reference/data-structures/static_range_minimum.md) | O(n) build and storage, O(1) query. Every interval must be nonempty. |
| GCD, bitwise OR, or another idempotent fold | [Sparse table](reference/data-structures/sparse_table.md) | O(n log n) storage, O(1) query. A sum over overlapping blocks counts shared values twice. |
| Associative order-sensitive fold | [Disjoint sparse table](reference/data-structures/disjoint_sparse_table.md) | O(n log n) storage, O(1) query. Reverse the operand order in a function-composition example to check your comparator convention. |
| Range rank and frequency | [Wavelet matrix](reference/data-structures/wavelet_matrix.md) | Logarithmic in the number of distinct values per query. Range endpoints and the requested rank are zero-based. |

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

[Algorithm selection guide](choose.md) · [Practice tracks](practice-tracks.md)

# C++17 reference guides

Add `-Iinclude` when compiling. Public declarations live in `namespace cp`. Indices and string offsets start at zero. Ranges use the half-open convention `[begin, end)`. Invalid indices violate the API contract. Each guide has an API summary, a correctness sketch, a complete example, and contest edge cases. Use the [selection guide](choose.md) when several headers fit. See the [practice guide](practice.md) for worked examples and the [verification matrix](verification.md) for each header's tests and judge submissions.

| Area | Reference guide | Complexity |
| --- | --- | --- |
| Data structures | [Ranked weight comparisons and bit flips](reference/data-structures/order_update_metrics.md) | Track certain stack comparisons or the longest equal-bit run after a point update |
| Data structures | [Disjoint set](reference/data-structures/disjoint_set.md) | Amortized near-constant union and find |
| Data structures | [Offline potential constraints](reference/data-structures/potential_constraints.md) | Group-valued equality constraints and relative-potential queries |
| Data structures | [Deque with ordered aggregation](reference/data-structures/aggregate_deque.md) | Amortized O(1) updates at both ends, O(1) ordered fold for constant-time operations |
| Data structures | [Queue with ordered aggregation](reference/data-structures/aggregate_queue.md) | Amortized O(1) push and pop, O(1) ordered fold for constant-time operations |
| Data structures | [Generated sliding window folds](reference/data-structures/sliding_window_folds.md) | O(n) time and O(1) or O(k) working space depending on the fold |
| Data structures | [Sliding window order statistics](reference/data-structures/sliding_window_statistics.md) | O(n log(n+1)) time using ranks and Fenwick counts |
| Data structures | [Fenwick tree](reference/data-structures/fenwick_tree.md) | O(n) build and O(log(n+1)) update, range sum, and frequency selection |
| Data structures | [2D Fenwick over indexed rows](reference/data-structures/dense_fenwick_tree_2d.md) | Point additions and prefix sums on dense rows and sparse columns |
| Data structures | [2D Fenwick tree](reference/data-structures/fenwick_tree_2d.md) | O(log²(P+1)) point additions and rectangle sums over P declared sites |
| Data structures | [Point update and range fold](reference/data-structures/point_range_fold.md) | O(n) build, O(log n) point update and ordered range fold |
| Data structures | [Segment tree](reference/data-structures/segment_tree.md) | O(n) build, O(log n) update, ordered fold, and boundary search, assuming constant-time combination |
| Data structures | [Prefix fold](reference/data-structures/prefix_fold.md) | Linear build and constant-time static sums or XORs |
| Data structures | [Dense grid range sums](reference/data-structures/grid_range_sum.md) | Static and updateable rectangle sums over a rectangular grid |
| Data structures | [Maximum-subarray summary](reference/data-structures/max_subarray_fold.md) | Ordered combination for prefix, suffix, and maximum subarray sums |
| Data structures | [Rollback union-find](reference/data-structures/rollback_union_find.md) | O(log n) find and union, O(1) snapshot and undo per union |
| Data structures | [Rollback disjoint set](reference/data-structures/rollback_disjoint_set.md) | O(log n) find and union, O(1) snapshot, O(k) undo of k successful unions |
| Data structures | [Implicit treap](reference/data-structures/implicit_treap.md) | Expected O(log(n+1)) edits, reversal, ordered folds, lazy updates, predicate splits, and node-position lookup |
| Data structures | [Lazy action](reference/data-structures/lazy_action.md) | Shared mapping and composition policy for treap and link-cut tree updates |
| Data structures | [Splay tree](reference/data-structures/splay_tree.md) | Amortized O(log n) ordered-set operations, ranks, and selection |
| Data structures | [Linear-space static range minimum](reference/data-structures/static_range_minimum.md) | O(n) build and space, O(1) nonempty argmin |
| Data structures | [Sparse table](reference/data-structures/sparse_table.md) | O(n log n) build and space, O(1) query with a constant-time operation |
| Data structures | [Disjoint sparse table](reference/data-structures/disjoint_sparse_table.md) | O(n log n) build and space, O(1) associative range fold for constant-time operations |
| Data structures | [Generic lazy segment tree](reference/data-structures/lazy_segment_tree.md) | O(n) build and space, O(log(n + 1)) range update, ordered range fold, boundary search, and point replacement for constant-time operations |
| Data structures | [Segment tree beats](reference/data-structures/segment_tree_beats.md) | O((n+q) log²(n+1)) for q mixed add, clamp, and sum operations |
| Data structures | [Persistent lazy segment tree](reference/data-structures/persistent_lazy_segment_tree.md) | O(log(n+1)) versioned update, interval copy, and query for constant-time callbacks |
| Data structures | [Range add and sum](reference/data-structures/range_add_sum.md) | O(n) build and space, O(log n) update and query |
| Data structures | [Wavelet matrix](reference/data-structures/wavelet_matrix.md) | O(n log(n+1)) build, O(1 + log(σ+1)) static range selection and counts for σ distinct values |
| Data structures | [Mo’s algorithm](reference/data-structures/mo_algorithm.md) | O(q log(q+1)) sorting and O(n sqrt(q) + q) window movements for q offline queries |
| Data structures | [Discrete Li Chao tree](reference/data-structures/li_chao_tree.md) | O(log(M+1)) line insertion and min query, O(log²(M+1)) segment insertion for M query coordinates |
| Graphs | [Grid covers, recoloring, and row-column quotas](reference/graphs/grid_assignment.md) | Find a smallest line cover, change all grid colors, or optimize a weighted quota selection |
| Graphs | [Constructing arrays from interval sums](reference/graphs/prefix_sum_constraints.md) | Solve a set of exact subarray-sum constraints and return one array |
| Graphs | [Adjacent swap, letter pair, and water puzzles](reference/graphs/state_puzzles.md) | Solve small board state searches and construct legal letter or water moves |
| Graphs | [Unweighted distances, girth, and two-path covers](reference/graphs/advanced_unweighted.md) | Run source-aware BFS, query the girth or exact-length walks, and construct priority orders or two-path covers |
| Graphs | [Strong and even-outdegree graph orientations](reference/graphs/edge_orientation.md) | Direct each undirected edge exactly once while preserving input indices |
| Graphs | [Minimum strong and bridge-free augmentations](reference/graphs/connectivity_augmentation.md) | Add a minimum number of connections to a directed graph or undirected tree |
| Graphs | [Exact graph coloring on small graphs](reference/graphs/exact_coloring.md) | Compute the chromatic number and reconstruct an optimal coloring of a simple graph |
| Graphs | [Minimum spanning tree edge queries](reference/graphs/mst_edge_queries.md) | Check which edges or edge sets can occur in an MST, and compute forced-edge costs |
| Graphs | [Route connectivity and mandatory vertices](reference/graphs/route_connectivity.md) | Answer vertex deletion reachability, find unavoidable vertices, and count arcs for reachability requests |
| Graphs | [Earliest connection under edge insertion](reference/graphs/connection_history.md) | O(M α(N) + N log(N+1)) preprocessing and O(log(N+1)) queries |
| Graphs | [Reachability by destination blocks](reference/graphs/blocked_reachability.md) | Packed transitive propagation with at most 16 words per condensed vertex |
| Graphs | [Simple graph from vertex degrees](reference/graphs/degree_sequence.md) | O((n+m) log(n+1)) reconstruction of an undirected graph |
| Graphs | [Hamiltonian paths in rectangular grids](reference/graphs/rectangular_hamilton_path.md) | O(rows × cols × (rows+cols)) decomposition with prescribed endpoints |
| Graphs | [Knight’s tour](reference/graphs/knight_tour.md) | Number an eight-by-eight board with legal knight moves from a given square |
| Graphs | [Functional graph](reference/graphs/functional_graph.md) | O(n (1 + log(D+1))) build for maximum tail depth D, O(log(D+1)) worst-case jump and distance |
| Graphs | [BFS, topological sort, DAG longest path](reference/graphs/unweighted_graph.md) | O(V + E) time for each, plus O(S) to scan S BFS source entries. O(V) additional space |
| Graphs | [Cycle witnesses with edge IDs](reference/graphs/edge_indexed_cycle.md) | O(V + E) directed and undirected multigraph cycles by input edge ID |
| Graphs | [Strongly connected components](reference/graphs/strongly_connected_components.md) | O(V + E) time and auxiliary space, with component IDs in topological order |
| Graphs | [Dominator tree](reference/graphs/dominator_tree.md) | O((V + E) log(V+1)) time and O(V + E) space for immediate dominators |
| Graphs | [Offline dynamic connectivity](reference/graphs/offline_dynamic_connectivity.md) | O(V + Q + I log(Q+1) log(V+1)) for I edge lifetimes over Q times, plus callback work |
| Graphs | [Minimum spanning forest](reference/graphs/minimum_spanning_forest.md) | O(V + E log(E + 1)) time, O(V + E) extra space |
| Graphs | [Directed arborescence](reference/graphs/directed_arborescence.md) | O((V+E) log(V+E+1)) minimum rooted directed spanning tree |
| Graphs | [Undirected Euler trail vertices](reference/graphs/undirected_euler_vertices.md) | O(V + E) walk over undirected adjacency |
| Graphs | [Eulerian walk from a fixed start](reference/graphs/eulerian_walk.md) | O(V + E) stack-based walk on edge-indexed adjacency |
| Graphs | [Eulerian traversal](reference/graphs/eulerian_trail.md) | O(V + E) directed or undirected trail construction |
| Graphs | [Vertex-block decomposition](reference/graphs/vertex_blocks.md) | O(V + E) vertex blocks in an undirected multigraph |
| Graphs | [Vertex blocks](reference/graphs/vertex_biconnected_blocks.md) | O(V + E) stack-based vertex block decomposition on indexed adjacency |
| Graphs | [Biconnectivity](reference/graphs/biconnectivity.md) | O(V + E) time and space for vertex blocks, articulation points, bridges, and bridge-free components |
| Trees | [Marked walks and separated vertices in trees](reference/trees/marked_tree_queries.md) | Connect endpoints while visiting selected vertices, or choose a maximum separated subset of a tree |
| Trees | [Exact rooted and unrooted tree isomorphism](reference/trees/tree_isomorphism.md) | Compare tree shapes and classify every rooted subtree |
| Trees | [Weighted tree diameter and path](reference/trees/weighted_tree_diameter.md) | O(n) maximum weighted distance with a vertex path |
| Trees | [Reconstruct trees from codes and traversals](reference/trees/tree_reconstruction.md) | Decode a Prüfer code or reconstruct postorder from preorder and inorder |
| Trees | [Cartesian tree](reference/trees/cartesian_tree.md) | O(n) heap-ordered tree with inorder indices |
| Trees | [Heavy-path layout](reference/trees/heavy_path_layout.md) | O(V) layout and O(log V) unordered path ranges |
| Trees | [Heavy-light decomposition](reference/trees/heavy_light.md) | O(n) build and space, O(log(n + 1)) time and segments for paths, O(1) subtree interval |
| Trees | [Virtual tree](reference/trees/virtual_tree.md) | O(k log(k+1) + k log(n+1)) time and O(k) query space for k terminals after linear preprocessing |
| Trees | [Link-cut tree](reference/trees/link_cut_tree.md) | Amortized O(log n) link, cut, rooted LCA, ordered path folds, and lazy path updates for constant-time value operations |
| Trees | [Centroid decomposition](reference/trees/centroid_decomposition.md) | O(n log n) decomposition and fixed-distance path counting |
| Trees | [Tree distance sums](reference/trees/tree_distance_sums.md) | O(n log(n+1)) build and O(log²(n+1)) point additions and distance-interval sums |
| Trees | [Tree rerooting](reference/trees/rerooting.md) | O(n) time and space with constant-time callbacks and fixed-size state |
| Trees | [Binary-lifting LCA](reference/trees/lowest_common_ancestor.md) | O(n log(n + 1)) build and space, O(log(n + 1)) ancestor, LCA and distance queries |
| Graphs | [Floyd–Warshall all-pairs shortest paths](reference/graphs/floyd_warshall.md) | O(V³ + E) time, constant-time pair queries, and negative-cycle flags |
| Graphs | [Bipartite two-coloring](reference/graphs/bipartite_coloring.md) | O(V + E) time for disconnected undirected graphs |
| Graphs | [Bellman–Ford and difference constraints](reference/graphs/bellman_ford.md) | O(VE + V) time, signed distances, negative cycles, and feasible potentials |
| Graphs | [Weighted DAG shortest paths](reference/graphs/dag_shortest_paths.md) | O(V + E) time with signed edge weights |
| Graphs | [0–1 BFS](reference/graphs/zero_one_bfs.md) | O(V + E) time for zero-one edge weights, O(V) auxiliary space |
| Graphs | [Dijkstra shortest paths](reference/graphs/shortest_paths.md) | O(V + E log(E + 1)) with a binary heap |
| Graphs | [2-SAT](reference/graphs/two_sat.md) | O(V + C) time and space, where V is the number of variables and C is the number of clauses |
| Graphs | [Batch 2-SAT](reference/graphs/solve_two_sat.md) | O(V+E) time and space |
| Graphs | [Minimum-cost flow](reference/graphs/min_cost_flow.md) | O(V²(V + E) log(VC + 2)) worst-case time and O(V + E) space, where C bounds the absolute arc cost |
| Graphs | [Successive shortest paths](reference/graphs/min_cost_max_flow.md) | O(VE + F(V + E log(E+1))) for F path augmentations, with no negative-cost residual cycle |
| Graphs | [Minimum-cost assignment](reference/graphs/assignment_matching.md) | O(R² C) complete rectangular assignment and total cost |
| Graphs | [Hungarian assignment](reference/graphs/hungarian_assignment.md) | O(R²C) minimum-cost assignment of R rows to distinct columns, with incremental insertion and dual potentials |
| Graphs | [General weighted matching](reference/graphs/general_weighted_matching.md) | O(V³) maximum-weight matching in an undirected graph, with optional unmatched vertices |
| Graphs | [Blossom matching](reference/graphs/blossom_matching.md) | O(V³ + VE) maximum-cardinality matching in an undirected graph |
| Graphs | [Bipartite matching and right mates](reference/graphs/bipartite_right_matching.md) | O((V+E)√V) unit-network flow |
| Graphs | [Hopcroft–Karp](reference/graphs/hopcroft_karp.md) | O((V + E) sqrt(V)) time for bipartite matching or minimum vertex cover |
| Graphs | [Gomory–Hu tree](reference/graphs/gomory_hu_tree.md) | V−1 max-flow runs, O(log V) pairwise minimum cut queries |
| Graphs | [Flow decomposition](reference/graphs/flow_decomposition.md) | O(V + E + L) time and space for paths and cycles with L output arc indices |
| Graphs | [Dinic maximum flow](reference/graphs/dinic_flow.md) | O(V²E) time and O(V+E) space |
| Graphs | [Dinic flow network](reference/graphs/flow_network.md) | O(V²E) worst case for general directed graphs |
| Strings | [Shortest word with a prescribed subsequence count](reference/strings/subsequence_construction.md) | Construct a shortest binary word with a given number of distinct nonempty subsequences |
| Strings | [Missing subsequences and balanced letter substrings](reference/strings/balanced_substrings.md) | Find a shortest absent subsequence and count substrings balanced across the input alphabet |
| Strings | [Distinct subsequences](reference/strings/distinct_subsequences.md) | Count distinct nonempty subsequences modulo a positive integer |
| Strings | [Inverse Burrows–Wheeler transform](reference/strings/inverse_burrows_wheeler.md) | Linear reconstruction of marker-terminated strings |
| Strings | [Minimum cyclic rotation](reference/strings/minimum_rotation.md) | O(n) time, O(1) auxiliary space |
| Strings | [Find occurrences of a pattern](reference/strings/pattern_occurrences.md) | O(n + m) time and O(m) auxiliary space |
| Strings | [KMP and prefix function](reference/strings/pattern_matching.md) | O(n + m) pattern search and O(n) prefix function |
| Strings | [Z-function](reference/strings/z_function.md) | O(n) prefix-match lengths |
| Strings | [Aho–Corasick](reference/strings/aho_corasick.md) | O(26S) build and space for S states, O(text length + S) occurrence counts |
| Strings | [Palindrome lengths](reference/strings/palindrome_lengths.md) | O(n) time and space for every character and gap |
| Strings | [Palindrome radii](reference/strings/palindrome_radii.md) | O(n) time and space for every center |
| Strings | [Palindromic tree](reference/strings/palindromic_tree.md) | Amortized O(n) total appends, O(d) snapshot for d distinct palindromes |
| Strings | [Suffix array and adjacent LCPs](reference/strings/suffix_array.md) | O(n) suffix array and LCPs, O(n) extra space |
| Strings | [Suffix index with adjacent LCPs](reference/strings/suffix_index.md) | O(n) build and extra space |
| Strings | [Suffix automaton](reference/strings/suffix_automaton.md) | O(n) build for lowercase text, O(pattern length) occurrence count |
| Mathematics | [Bouncing balls, knight moves, and the mex grid](reference/mathematics/lattice_motion.md) | Compute diagonal reflection states, infinite-board knight distances, and individual mex grid cells |
| Mathematics | [Minimum decimal digit subtractions](reference/mathematics/decimal_digit_removal.md) | Reach zero by repeatedly subtracting a nonzero decimal digit of the current integer |
| Mathematics | [Digit budgets and counting with products, averages, and sums](reference/mathematics/additional_counting.md) | Count constrained selections and reconstruct lists from pair sums |
| Mathematics | [Counting permutations with local constraints](reference/mathematics/permutation_counting.md) | Count permutation inversions, descents, score comparisons, and orderings with forbidden neighbors |
| Mathematics | [Sparse grid paths, bishop placements, and grid completion](reference/mathematics/grid_counting.md) | Count sparse monotone paths, nonattacking bishops, or two disjoint permutations in a partially filled grid |
| Mathematics | [Surjective sequences modulo a prime](reference/mathematics/modular_combinatorics.md) | Count sequences using every symbol in the alphabet |
| Mathematics | [Tournament and functional graph component distributions](reference/mathematics/combinatorial_distributions.md) | Count labeled graphs with a prescribed component count |
| Mathematics | [Subset XOR basis](reference/mathematics/xor_basis.md) | O(B) insertion, O(B²+kB) sorted enumeration for k results |
| Mathematics | [Modular square matrices](reference/mathematics/modular_matrix.md) | O(n³) multiplication, O(n³ log(k+1) + n²) power |
| Mathematics | [Gaussian elimination and determinants](reference/mathematics/modular_elimination.md) | O(RC min(R,C)) field elimination, O(n³ log(m+1)) determinant modulo m |
| Mathematics | [Packed binary Gaussian elimination](reference/mathematics/binary_elimination.md) | O(R min(R,C) ceil(C/64) + RC) binary-field reduction, rank, systems, and inversion |
| Mathematics | [Packed binary matrix operations](reference/mathematics/binary_matrix_operations.md) | Packed matrix products and intersections of binary bases |
| Mathematics | [Real linear systems](reference/mathematics/real_linear_system.md) | O(RC min(R,C)) partial-pivot elimination with a nullspace basis |
| Mathematics | [Counting with divisibility](reference/mathematics/divisibility_counts.md) | O(L log L) divisor scan, O(2^k) prime coverage after sorting, O(sqrt(n)) divisor sum |
| Mathematics | [Exact decimal rounding of count ratios](reference/mathematics/exact_decimal_ratio.md) | O(L log(bound * 10⁶ + 1)) time, O(L) space for L limbs |
| Mathematics | [Minimum cost with an exact walk length](reference/mathematics/fixed_walk_cost.md) | O(n³ log(k+1) + n²) time and O(n²) space |
| Mathematics | [Decomposition into four squares](reference/mathematics/four_squares.md) | O(B) preprocessing and O(sqrt(B) + log n) per query, B = 25,300 |
| Mathematics | [Impartial heap games](reference/mathematics/impartial_games.md) | O(n) heap checks, O(Lk + k log k) subtraction table, O(L²) split table |
| Mathematics | [Permutation ranks and elimination](reference/mathematics/permutation_index.md) | O(n²) ranking, O(log n) step-two elimination, O(n) derangements |
| Mathematics | [Empty vertices after independent walks](reference/mathematics/random_walk_occupancy.md) | O(V² + steps * VE) time and O(V) auxiliary space |
| Mathematics | [Modular power](reference/mathematics/modular_power.md) | O(log(k + 1)) for exponent k and a 32-bit modulus greater than one |
| Mathematics | [Linear program optimum](reference/mathematics/simplex_value.md) | O(mn) per tableau pivot |
| Mathematics | [Two-phase simplex](reference/mathematics/simplex.md) | O(RC) work per tableau pivot, with optimal, infeasible and unbounded statuses |
| Mathematics | [Binomial coefficient](reference/mathematics/binomial.md) | O(min(k, n − k) log n) worst-case time |
| Geometry | [Nearest sites in Manhattan distance](reference/geometry/nearest_manhattan.md) | Find each query point’s distance to its closest site in an offline batch |
| Geometry | [Integer point predicates](reference/geometry/integer_point.md) | Exact orientation and squared distance |
| Geometry | [Convex hull diameter](reference/geometry/hull_diameter.md) | O(n) furthest pair on a strict convex hull |
| Geometry | [Convex hull](reference/geometry/convex_hull.md) | O(n log n) time and O(n) extra space |
| Geometry | [Manhattan distances](reference/geometry/manhattan_distance.md) | Insertion-only diameter and exact pairwise distance total |
| Geometry | [Manhattan minimum spanning tree](reference/geometry/manhattan_spanning_tree.md) | O(n log(n+1)) time, O(n) extra space |
| Geometry | [Orthogonal path](reference/geometry/orthogonal_path.md) | Find the first repeated point in an integer orthogonal walk |
| Geometry | [Closed segment intersection](reference/geometry/segment_intersection.md) | O(1) with exact integer predicates |
| Geometry | [Polygon area and point location](reference/geometry/polygon.md) | O(n) time and O(1) extra space |
| Geometry | [Polygon centroid](reference/geometry/polygon_centroid.md) | O(n) area centroid of a simple polygon. Empty at zero area. |
| Geometry | [Convex polygon clipping](reference/geometry/convex_polygon_clipping.md) | O(n) directed half-plane cut. Repeat for a convex window. |
| Geometry | [Polygon union area](reference/geometry/polygon_union_area.md) | O(E² log E) union of simple CCW integer polygons. |
| Geometry | [Half-plane intersection](reference/geometry/half_plane_intersection.md) | O(n log n) intersection of left half-planes inside a box. |
| Geometry | [Minkowski sum](reference/geometry/minkowski_sum.md) | O(n+m) exact sum of strictly convex CCW integer hulls. |
| Geometry | [Convex polygon distance](reference/geometry/convex_polygon_distance.md) | O(n+m) minimum Euclidean distance. Zero for contact or overlap. |
| Geometry | [Convex polygon point queries](reference/geometry/convex_polygon_queries.md) | O(log n) exact outside, boundary, or inside queries |
| Geometry | [Minimum enclosing circle](reference/geometry/minimum_enclosing_circle.md) | Expected O(n), exact integer boundary tests |
| Geometry | [Line–hull intersection](reference/geometry/line_hull_intersection.md) | O(log n) exact intersection type and edge indices after O(n) preprocessing |
| Geometry | [Circle–circle intersection](reference/geometry/circle_intersection.md) | O(1) intersection points and coincidence classification |
| Geometry | [Line–circle intersection](reference/geometry/line_circle_intersection.md) | O(1) infinite line. 0, 1 or 2 points in line order. |
| Geometry | [Circumcircle](reference/geometry/circumcircle.md) | O(1) circle through three points. Empty when the determinant is zero. |
| Geometry | [Triangle incircle](reference/geometry/triangle_incircle.md) | O(1) incenter and inradius. Empty at zero area. |
| Geometry | [Circle–circle overlap area](reference/geometry/circle_overlap_area.md) | O(1) disk intersection area. Nonnegative radii. |
| Geometry | [Circle tangents](reference/geometry/circle_tangents.md) | O(1) common tangents or tangents through a point |
| Geometry | [Circle–polygon intersection area](reference/geometry/circle_polygon_area.md) | O(n) common area for a disk and a simple polygon |
| Geometry | [Delaunay triangulation](reference/geometry/delaunay.md) | O(n log n) exact triangulation and edge set |
| Geometry | [3D convex hull](reference/geometry/convex_hull_3d.md) | Expected O(n²) outward triangles with exact side tests |
| Geometry | [Polyhedron volume](reference/geometry/polyhedron_volume.md) | O(F) exact signed six-times-volume. Closed oriented triangles. Coordinates in [-1e9, 1e9]. |
| Geometry | [Spherical distance](reference/geometry/spherical_distance.md) | O(1) great-circle arc length. Latitude then longitude in radians. |
| Geometry | [Closest points by sweep](reference/geometry/closest_points.md) | O(n log n) time and O(n) extra space |
| Geometry | [Closest pair](reference/geometry/closest_pair.md) | O(n log(n+1)) time and O(n) extra space |
| Geometry | [Furthest pair](reference/geometry/furthest_pair.md) | O(n log(n+1)) for hull construction and calipers, O(n) space |
| Geometry | [Rectangle union](reference/geometry/rectangle_union.md) | O(n log(n+1)) sweep for area and perimeter |
| Geometry | [Orthogonal intersections](reference/geometry/orthogonal_intersections.md) | O(n log(n+1)) count over n axis-aligned segments |
| Geometry | [Static rectangle sums](reference/geometry/static_rectangle_sum.md) | O((P+Q) log(P+Q+1)) for P points and Q queries |
| Mathematics | [Bounded prime and divisor queries](reference/mathematics/prime_sieve.md) | O(L) time and space through L, O(1) primality and O(log(n+1)) divisor count |
| Mathematics | [Binomial coefficients modulo a prime](reference/mathematics/prime_binomial.md) | O(L + log p) build through L, one step per base-p query digit |
| Interactive problems | [Interactive search and reconstruction](reference/interactive/protocol_algorithms.md) | Bounded binary search, merge comparisons, bit probes, and inversion feedback |
| Introductory problems | [Distinct-sum grids and L-tromino tilings](reference/introductory/grid_board_constructions.md) | Linear time in the output area |
| Introductory problems | [Integer sequences and digit positions](reference/introductory/integer_sequences.md) | Linear scans, O(log(n+1)) factorial or digit queries, O(1) spiral and coin piles |
| Introductory problems | [Constructive permutations, partitions, and moves](reference/introductory/constructive_sequences.md) | O(n) for permutations and partitions, O(1) Gray lookup, O(2^n) Hanoi enumeration |
| Introductory problems | [Knight distances and constructive grid entries](reference/introductory/grid_constructions.md) | O(1) pair and mex queries, O(n²) knight BFS, O(RC) recoloring |
| Introductory problems | [Split, queen, and Hamiltonian grid search](reference/introductory/exhaustive_search.md) | O(n·2^ceil(n/2)) partition and subset-sum search, fixed-board backtracking for queens and grid paths |
| Strings | [Runs and string reorderings](reference/strings/string_reordering.md) | O(n) run and rearrangement queries, O(n log(n+1) + Pn) enumeration for P distinct words |
| Sorting and searching | [Ranked subset sums and disjoint equal sums](reference/sorting-searching/subset_sum_enumeration.md) | Enumerate the smallest signed subset sums or construct two disjoint subsets of equal weight |
| Sorting and searching | [Isotonic adjustment, assignment, pairing, and stick costs](reference/sorting-searching/partition_optimization.md) | Optimize monotone arrays, circular transfers, hiring, one-dimensional pairs, and stick partitions |
| Sorting and searching | [Permutation sorting witnesses](reference/sorting-searching/permutation_sort_witnesses.md) | Construct an optimal swap-round schedule, bounded reversal sequence, or two-stack assignment |
| Sorting and searching | [Distinct intervals, circular partitions, and rectangle maxima](reference/sorting-searching/interval_array_counts.md) | Count distinct values and partitions, split a circular array, or compute a largest rectangle |
| Sorting and searching | [Bubble sort, permutation reconstruction, and sorting costs](reference/sorting-searching/permutation_tools.md) | Predict bubble passes and evaluate permutations, subsequences, and adjacent-swap costs |
| Sorting and searching | [Maximum suffix and combined prefix averages](reference/sorting-searching/prefix_averages.md) | Find longest maximum-average ending subarrays and pick a prefix from each of two arrays |
| Sorting and searching | [Constrained permutation constructions](reference/sorting-searching/permutation_constructions.md) | O(n) constructions with inversion, subsequence, position or prime-sum constraints |
| Sorting and searching | [XOR subarray extrema and support](reference/sorting-searching/xor_subarrays.md) | O(nB) maximum and O(n+M log(M+1)) exact support |
| Sorting and searching | [Greedy algorithms on sorted values](reference/sorting-searching/sorted_greedy.md) | O(n log(n+1)) time for one array, including sorting or tower insertion |
| Sorting and searching | [Ordered updates and Josephus elimination](reference/sorting-searching/ordered_updates.md) | O(log(n+1)) price and gap updates, O(1) collecting swaps, O(n log(n+1)) Josephus order |
| Sorting and searching | [Greedy interval and deadline scheduling](reference/sorting-searching/scheduling.md) | O(n log(n+1)) occupancy and scheduling, O(n) two-reader finish time |
| Sorting and searching | [Count closed interval containments](reference/sorting-searching/interval_containment.md) | O(n log(n+1)) time and O(n) space |
| Sorting and searching | [Subarray sums and distinct-value windows](reference/sorting-searching/subarray_search.md) | O(n) sliding sums and maximum queries, O(n log(n+1)) signed counts or compressed windows |
| Sorting and searching | [Sliding histogram rectangle areas](reference/sorting-searching/sliding_histogram_area.md) | O(n log²(w+1)) time and O(n+w) space for w windows |
| Sorting and searching | [Monotone feasibility and previous smaller values](reference/sorting-searching/monotone_search.md) | O(n log(U+2)) feasibility search and O(n) previous-smaller queries |
| Sorting and searching | [Find two-, three-, and four-value sum witnesses](reference/sorting-searching/sum_witnesses.md) | O(n log(n+1)) two-sum, O(n²) three-sum, O(n² log(n+1)) four-sum |
| Dynamic programming | [Rectangle size distribution and ladder transport](reference/dynamic-programming/grid_histogram_distribution.md) | Count clear rectangles by both dimensions or rebalance coins in two rows |
| Dynamic programming | [Component sizes, difference witnesses, and bounded selection](reference/dynamic-programming/bounded_selection.md) | Combine graph components, construct difference operations, or count and optimize bounded selections |
| Dynamic programming | [Letter subgrid counts](reference/dynamic-programming/letter_subgrid_counts.md) | Count filled, border-only, or alphabet-covering squares and rectangles |
| Dynamic programming | [Adjacent equal-pair removals](reference/dynamic-programming/equal_pair_removals.md) | Count histories that delete a string by removing equal adjacent pairs |
| Dynamic programming | [Counting with rolling dynamic programs](reference/dynamic-programming/counting_recurrences.md) | O(kT + k log k) coin sums, O(nm) array counts, O(H) tower table |
| Dynamic programming | [Decimal digit dynamic programs](reference/dynamic-programming/digit_dp.md) | O(n log(n+1)) subtraction, O(10² log(B+2)) prefix count |
| Dynamic programming | [Domino tilings by column profiles](reference/dynamic-programming/domino_tilings.md) | O(W · 3^W + H(2^W + T)) time for T profile transitions |
| Dynamic programming | [Right and down grid paths](reference/dynamic-programming/grid_path_dp.md) | O(RC) time, one counting row or one diagonal frontier |
| Dynamic programming | [Interval cuts, end games and scheduling](reference/dynamic-programming/interval_dp.md) | O(RC(R+C)) cutting, O(n²) end games, O(n log n) scheduling |
| Dynamic programming | [Subset sums and minimum bins](reference/dynamic-programming/subset_dp.md) | O(nT+n+T) subset sums and O(n·2^n) minimum bins |
| Dynamic programming | [Longest common subsequence](reference/dynamic-programming/longest_common_subsequence.md) | O(nm) time, O(min(n,m)) space for length or O(nm) for reconstruction |
| Dynamic programming | [Longest increasing subsequence](reference/dynamic-programming/longest_increasing_subsequence.md) | O(n log(n + 1)) time and O(n) extra space |
| Dynamic programming | [Levenshtein edit distance](reference/dynamic-programming/edit_distance.md) | O(nm + n + m) time and O(min(n,m) + 1) extra space |
| Dynamic programming | [0/1 knapsack and minimum coins](reference/dynamic-programming/knapsack.md) | O(n(C+1)) time and O(C+1) space for n items or denominations and capacity C |
| Dynamic programming | [Hamiltonian path counts](reference/dynamic-programming/hamiltonian_paths.md) | O(2^k(k+E) + V) time for k intermediate vertices |
| Dynamic programming | [Divide-and-conquer partition DP](reference/dynamic-programming/divide_conquer_dp.md) | O(k n log(n+1)) time, O(n) space for k nonempty groups and monotone optimal splits |
| Dynamic programming | [Knuth interval optimization](reference/dynamic-programming/knuth_optimization.md) | O(n²) time and space for interval costs with Knuth split bounds |
| Dynamic programming | [Convex min-plus convolution](reference/dynamic-programming/min_plus_convolution.md) | O((n+m) log(n+m+1)) for a discrete convex operand |
| Numerical algorithms | [Exact subset GCD and binary substring distributions](reference/numerical-algorithms/subset_and_substring_distributions.md) | Count subsets by greatest common divisor and binary substrings by their number of ones |
| Numerical algorithms | [XOR pyramid rows and diagonal](reference/numerical-algorithms/xor_pyramid.md) | O(n) peak and O(n log(n+1)) rows or diagonal |
| Numerical algorithms | [Bit counts and mask transforms](reference/numerical-algorithms/mask_transforms.md) | O(log(n+1)) prefix counts and O(M log(M+1)) mask transforms |
| Numerical algorithms | [Packed Hamming and corner counts](reference/numerical-algorithms/packed_counts.md) | O(n²) Hamming search, packed binary intersections, and uppercase pair detection |
| Numerical algorithms | [Exact 998244353 convolution](reference/numerical-algorithms/convolution_998244353.md) | O(n log n) exact product modulo 998244353 |
| Numerical algorithms | [Exact modular convolution](reference/numerical-algorithms/modular_convolution.md) | O(p log p) time and O(p) space, where p is the next power of two at least as long as the output |
| Numerical algorithms | [Formal power series](reference/numerical-algorithms/formal_power_series.md) | O(n log(n+1)) for n coefficients modulo 998244353 |
| Numerical algorithms | [Polynomial summation](reference/numerical-algorithms/polynomial_summation.md) | Bernoulli numbers and polynomial prefix sums by series inversion and convolution |
| Numerical algorithms | [Sparse formal power series](reference/numerical-algorithms/sparse_formal_power_series.md) | O(NK) inverse, logarithm, and exponential for K terms and N output coefficients |
| Numerical algorithms | [Formal series composition and reversion](reference/numerical-algorithms/formal_series_composition.md) | O(n log²(n+1)) in the requested precision |
| Numerical algorithms | [Polynomial shift and division](reference/numerical-algorithms/polynomial_arithmetic.md) | O(n log(n+1)) Taylor shift and Euclidean quotient/remainder modulo 998244353 |
| Numerical algorithms | [Polynomial multipoint evaluation](reference/numerical-algorithms/multipoint_evaluation.md) | O(n log(n+1) + m log²(m+1)) for n coefficients and m points modulo 998244353 |
| Numerical algorithms | [Linear recurrences](reference/numerical-algorithms/linear_recurrence.md) | O(N²) inference and O(d log(d+1) log(k+1)) term evaluation modulo 998244353 |
| Numerical algorithms | [Bitwise convolution](reference/numerical-algorithms/bitwise_convolution.md) | O(n log(n+1)) time over n masks for AND, OR, or XOR |
| Numerical algorithms | [Subset convolution](reference/numerical-algorithms/subset_convolution.md) | O(2^d (d+1)²) time and O(2^d (d+1)) space for d-bit masks |
| Numerical algorithms | [FFT convolution](reference/numerical-algorithms/convolution.md) | O(p log p) time and O(p) space, where p is the next power of two at least as long as the output |

## Run a reference example

Copy a guide's C++ block into a file, or export it directly from Markdown. The second argument selects one header. Omit it to export every example.

```sh
python3 tools/reference_examples.py /tmp/cp-reference data-structures/disjoint_set.hpp
c++ -std=c++17 -Iinclude /tmp/cp-reference/data-structures/disjoint_set.cpp -o /tmp/cp-disjoint-set
/tmp/cp-disjoint-set
```

The exporter writes the program and a matching `.out` file. `tests/run.sh` compiles and runs those exact programs and compares their output with the guides. It also checks header self-containment, randomized and exhaustive reference comparisons, and independent compilation of bundled submissions. Set `SANITIZE=1 CXX=clang++` for AddressSanitizer and UndefinedBehaviorSanitizer.

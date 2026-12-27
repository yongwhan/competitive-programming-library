# Historical algorithm index

Browse the archived snippets and standalone programs by topic. Each row shows the former root filename, source confidence, syntax status, and related maintained API when available. The [maintained header guide](headers.md) covers the supported C++17 APIs. The [file audit](legacy-audit.md) records source notes, standalone syntax results, and related maintained headers.

## Data structures

| Algorithm or example | Former filename | Source evidence | GNU syntax | Related maintained API |
| --- | --- | --- | --- | --- |
| [3D Fenwick tree](../legacy/data-structures/fenwick_tree_3d.cpp) | `3d_bit.cpp` | Unresolved | Pass · program-shaped | — |
| [Disjoint-set union (CP book)](../legacy/data-structures/disjoint_set_cpbook.cpp) | `halim_unionfind.cpp` | Match | Pass · program-shaped | [disjoint_set](../include/data-structures/disjoint_set.hpp) |
| [Disjoint-set union (Jongman)](../legacy/data-structures/disjoint_set_jongman.cpp) | `jongman_disjointSet.cpp` | Match | Pass · program-shaped | [disjoint_set](../include/data-structures/disjoint_set.hpp) |
| [Disjoint-set union with query input](../legacy/data-structures/disjoint_set.cpp) | `union_find.cpp` | Unresolved | Pass · program-shaped | [disjoint_set](../include/data-structures/disjoint_set.hpp) |
| [Fenwick tree (Jongman)](../legacy/data-structures/fenwick_tree_jongman.cpp) | `jongman_fenwick.cpp` | Match | Pass · snippet | [fenwick_tree](../include/data-structures/fenwick_tree.hpp) |
| [Fenwick tree demonstration (CP book)](../legacy/data-structures/fenwick_tree_cpbook.cpp) | `halim_fenwicktree.cpp` | Lead | Pass · program-shaped | [fenwick_tree](../include/data-structures/fenwick_tree.hpp) |
| [Fenwick tree with prefix search](../legacy/data-structures/fenwick_tree_prefix_search.cpp) | `bit.cpp` | Unresolved | Pass · snippet | [fenwick_tree](../include/data-structures/fenwick_tree.hpp) |
| [Iterative segment tree with a custom combine operation](../legacy/data-structures/segment_tree_power_of_two_blocks.cpp) | `segtree.cpp` | Unresolved | Fails · undeclared `N` | [segment_tree](../include/data-structures/segment_tree.hpp) |
| [Priority queue with a configurable comparator](../legacy/data-structures/priority_queue_comparator.cpp) | `pqueue.cpp` | Unresolved | Pass · program-shaped | — |
| [Range maximum query with power-of-two blocks](../legacy/data-structures/range_maximum_power_of_two_blocks.cpp) | `rmq.cpp` | Unresolved | Fails · unqualified `max` | [sparse_table](../include/data-structures/sparse_table.hpp) |
| [Range minimum query with a segment tree (Jongman)](../legacy/data-structures/segment_tree_range_minimum_jongman.cpp) | `jongman_rmq.cpp` | Match | Pass · program-shaped | [segment_tree](../include/data-structures/segment_tree.hpp) |
| [Segment tree demonstration (CP book)](../legacy/data-structures/segment_tree_cpbook.cpp) | `halim_segmenttree_ds.cpp` | Match | Pass · program-shaped | [segment_tree](../include/data-structures/segment_tree.hpp) |
| [Splay tree](../legacy/data-structures/splay_tree.cpp) | `splay.cpp` | Unresolved | Pass · snippet | [splay_tree](../include/data-structures/splay_tree.hpp) |

## Graph traversal and connectivity

| Algorithm or example | Former filename | Source evidence | GNU syntax | Related maintained API |
| --- | --- | --- | --- | --- |
| [Articulation points](../legacy/graphs/traversal/articulation_points.cpp) | `articulation_point.cpp` | Match | Pass · program-shaped | [biconnectivity](../include/graphs/biconnectivity.hpp) |
| [Articulation points and bridges (CP book)](../legacy/graphs/traversal/articulation_points_and_bridges_cpbook.cpp) | `halim_articulationPointAndBridge.cpp` | Match | Pass · program-shaped | [biconnectivity](../include/graphs/biconnectivity.hpp) |
| [Breadth-first search (CP book)](../legacy/graphs/traversal/breadth_first_search_cpbook.cpp) | `ch4_04_bfs.cpp` | Match | Pass · program-shaped | [unweighted_graph](../include/graphs/unweighted_graph.hpp) |
| [Cycle sizes in a functional graph](../legacy/graphs/traversal/functional_graph_cycle_sizes.cpp) | `find_cycle_size.cpp` | Unresolved | Pass · program-shaped | — |
| [Depth-first search examples (CP book)](../legacy/graphs/traversal/depth_first_search_examples_cpbook.cpp) | `halim_ch4_01_dfs.cpp` | Match | Pass · program-shaped | [unweighted_graph](../include/graphs/unweighted_graph.hpp) |
| [Eulerian circuit](../legacy/graphs/traversal/eulerian_circuit.cpp) | `eulerpath.cpp` | Unresolved | Fails · undeclared `fin` | [eulerian_trail](../include/graphs/eulerian_trail.hpp) |
| [Flood fill for UVa 469](../legacy/graphs/traversal/flood_fill_uva_469.cpp) | `ch4_02_UVa469.cpp` | Match | Pass · program-shaped | — |
| [Hierholzer's algorithm (CP book)](../legacy/graphs/traversal/hierholzer_cpbook.cpp) | `halim_hierholzer.cpp` | Match | Pass · snippet | [eulerian_trail](../include/graphs/eulerian_trail.hpp) |
| [Strongly connected components (CP book)](../legacy/graphs/traversal/strongly_connected_components_cpbook.cpp) | `halim_scc.cpp` | Lead | Pass · program-shaped | [unweighted_graph](../include/graphs/unweighted_graph.hpp) |
| [Strongly connected components with Tarjan's algorithm](../legacy/graphs/traversal/strongly_connected_components_tarjan.cpp) | `scc.cpp` | Unresolved | Pass · program-shaped | [unweighted_graph](../include/graphs/unweighted_graph.hpp) |

## Shortest paths and spanning trees

| Algorithm or example | Former filename | Source evidence | GNU syntax | Related maintained API |
| --- | --- | --- | --- | --- |
| [Bellman–Ford algorithm (CP book)](../legacy/graphs/shortest-paths/bellman_ford_cpbook.cpp) | `ch4_06_bellman_ford.cpp` | Match | Pass · program-shaped | [bellman_ford](../include/graphs/bellman_ford.hpp) |
| [Dijkstra's algorithm (CP book)](../legacy/graphs/shortest-paths/dijkstra_cpbook.cpp) | `ch4_05_dijkstra.cpp` | Lead | Pass · program-shaped | [shortest_paths](../include/graphs/shortest_paths.hpp) |
| [Dijkstra's algorithm (Jongman)](../legacy/graphs/shortest-paths/dijkstra_jongman.cpp) | `jongman_dijkstra.cpp` | Lead | Pass · program-shaped | [shortest_paths](../include/graphs/shortest_paths.hpp) |
| [Dijkstra's algorithm with a custom heap](../legacy/graphs/shortest-paths/dijkstra_custom_heap.cpp) | `dijkstra.cpp` | Unresolved | Pass · program-shaped | [shortest_paths](../include/graphs/shortest_paths.hpp) |
| [Dijkstra's algorithm with a multimap](../legacy/graphs/shortest-paths/dijkstra_multimap.cpp) | `dijkstra_mlogn.cpp` | Unresolved | Fails · undeclared `fin` | [shortest_paths](../include/graphs/shortest_paths.hpp) |
| [Floyd–Warshall algorithm (CP book)](../legacy/graphs/shortest-paths/floyd_warshall_cpbook.cpp) | `ch4_07_floyd_warshall.cpp` | Match | Pass · program-shaped | — |
| [Kruskal and Prim demonstrations (CP book)](../legacy/graphs/spanning-trees/kruskal_and_prim_cpbook.cpp) | `ch4_03_kruskal_prim.cpp` | Match | Pass · program-shaped | [minimum_spanning_forest](../include/graphs/minimum_spanning_forest.hpp) |
| [Kruskal's algorithm (Jongman)](../legacy/graphs/spanning-trees/kruskal_jongman.cpp) | `jongman_kruskal.cpp` | Match | Pass · program-shaped | [minimum_spanning_forest](../include/graphs/minimum_spanning_forest.hpp) |

## Flow and matching

| Algorithm or example | Former filename | Source evidence | GNU syntax | Related maintained API |
| --- | --- | --- | --- | --- |
| [Bipartite matching with an adjacency matrix](../legacy/graphs/matching/bipartite_matching_matrix.cpp) | `max_matching.cpp` | Unresolved | Fails · undeclared `MAX` | [flow_network](../include/graphs/flow_network.hpp) |
| [Blossom algorithm for general matching](../legacy/graphs/matching/blossom_general_matching.cpp) | `blossom.cpp` | Unresolved | Pass · program-shaped | [blossom_matching](../include/graphs/blossom_matching.hpp) |
| [Dinic maximum flow with explicit edge flow](../legacy/graphs/flow/dinic_explicit_flow.cpp) | `maxflow.cpp` | Unresolved | Pass · snippet | [flow_network](../include/graphs/flow_network.hpp) |
| [Dinic maximum flow with residual capacities](../legacy/graphs/flow/dinic_residual_capacities.cpp) | `dinic.cpp` | Match | Pass · program-shaped | [flow_network](../include/graphs/flow_network.hpp) |
| [Edmonds–Karp maximum flow (CP book)](../legacy/graphs/flow/edmonds_karp_cpbook.cpp) | `ch4_08_edmonds_karp.cpp` | Lead | Fails · undeclared `memset` | [flow_network](../include/graphs/flow_network.hpp) |
| [Kuhn's bipartite matching algorithm](../legacy/graphs/matching/kuhn_bipartite_matching.cpp) | `kuhn.cpp` | Match | Pass · program-shaped | [flow_network](../include/graphs/flow_network.hpp) |
| [Maximum bipartite matching (CP book)](../legacy/graphs/matching/bipartite_matching_cpbook.cpp) | `ch4_09_mcbm.cpp` | Match | Pass · program-shaped | [hopcroft_karp](../include/graphs/hopcroft_karp.hpp) |
| [Minimum-cost maximum flow (Tourist)](../legacy/graphs/flow/min_cost_max_flow_tourist.cpp) | `tourist_mincostmaxflow.cpp` | Match | Pass · program-shaped | [min_cost_flow](../include/graphs/min_cost_flow.hpp) |

## Trees

| Algorithm or example | Former filename | Source evidence | GNU syntax | Related maintained API |
| --- | --- | --- | --- | --- |
| [Lowest common ancestor with Euler tour and RMQ](../legacy/trees/lowest_common_ancestor_euler_tour.cpp) | `lca.cpp` | Match | Pass · program-shaped | [lowest_common_ancestor](../include/trees/lowest_common_ancestor.hpp) |
| [Preorder, inorder, and postorder traversal](../legacy/trees/binary_tree_traversals.cpp) | `tree.cpp` | Unresolved | Pass · program-shaped | — |
| [Tree diameter with adjacency lists](../legacy/trees/tree_diameter_adjacency_list.cpp) | `get_tree_diameter.cpp` | Unresolved | Pass · program-shaped | — |
| [Tree diameter with an adjacency matrix](../legacy/trees/tree_diameter_adjacency_matrix.cpp) | `get_diam_tree.cpp` | Unresolved | Pass · program-shaped | — |

## Strings

| Algorithm or example | Former filename | Source evidence | GNU syntax | Related maintained API |
| --- | --- | --- | --- | --- |
| [Knuth–Morris–Pratt matching](../legacy/strings/kmp_matching.cpp) | `kmp.cpp` | Unresolved | Pass · program-shaped | [pattern_matching](../include/strings/pattern_matching.hpp) |
| [Knuth–Morris–Pratt matching (Jongman)](../legacy/strings/kmp_matching_jongman.cpp) | `jongman_kmp.cpp` | Match | Pass · program-shaped | [pattern_matching](../include/strings/pattern_matching.hpp) |
| [Longest common substring](../legacy/strings/longest_common_substring.cpp) | `longest_common_substring.cpp` | Unresolved | Pass · program-shaped | — |
| [Palindrome radii with Manacher's algorithm](../legacy/strings/manacher_palindrome_radii.cpp) | `manacher.cpp` | Match | Pass · program-shaped | [palindrome_radii](../include/strings/palindrome_radii.hpp) |
| [String borders using KMP preprocessing](../legacy/strings/prefix_suffix_borders.cpp) | `prefixsuffix.cpp` | Unresolved | Pass · program-shaped | [pattern_matching](../include/strings/pattern_matching.hpp) |
| [Suffix array and adjacent LCPs](../legacy/strings/suffix_array_and_lcp.cpp) | `suffix-array.cpp` | Match | Pass · program-shaped | [suffix_array](../include/strings/suffix_array.hpp) |
| [Suffix array construction (Jongman)](../legacy/strings/suffix_array_jongman.cpp) | `jongman_suffixarray.cpp` | Match | Pass · program-shaped | [suffix_array](../include/strings/suffix_array.hpp) |
| [Suffix automaton](../legacy/strings/suffix_automaton.cpp) | `suffix_automaton.cpp` | Match | Fails · missing `state::length` | [suffix_automaton](../include/strings/suffix_automaton.hpp) |
| [Z-function](../legacy/strings/z_function.cpp) | `z_function.cpp` | Match | Pass · program-shaped | [pattern_matching](../include/strings/pattern_matching.hpp) |

## Mathematics and numerical algorithms

| Algorithm or example | Former filename | Source evidence | GNU syntax | Related maintained API |
| --- | --- | --- | --- | --- |
| [Arbitrary-precision integer arithmetic](../legacy/mathematics/big_integer_arithmetic.cpp) | `bigint.cpp` | Match | Pass · program-shaped | — |
| [Big integer class](../legacy/mathematics/big_integer_class.cpp) | `bigop_class.cpp` | Unresolved | Pass · program-shaped | — |
| [Big integer class (identical archive copy)](../legacy/mathematics/big_integer_class_duplicate.cpp) | `bigop_opt_class.cpp` | Unresolved | Pass · program-shaped | — |
| [Big integer multiplication with Karatsuba](../legacy/mathematics/big_integer_karatsuba.cpp) | `karatsuba.cpp` | Lead | Pass · program-shaped | — |
| [Binary exponentiation](../legacy/mathematics/binary_exponentiation.cpp) | `binpow.cpp` | Lead | Pass · snippet | — |
| [Euler's totient, modular powers, and inverses](../legacy/mathematics/totient_and_modular_arithmetic.cpp) | `math.cpp` | Lead | Pass · program-shaped | — |
| [FFT and integer convolution](../legacy/numerical-algorithms/fft_convolution.cpp) | `fft.cpp` | Match | Pass · program-shaped | [convolution](../include/numerical-algorithms/convolution.hpp) |
| [Fraction arithmetic](../legacy/mathematics/fraction_arithmetic.cpp) | `fraction.cpp` | Unresolved | Pass · program-shaped | — |
| [GCD, LCM, and extended Euclid](../legacy/mathematics/euclidean_algorithms.cpp) | `euclid.cpp` | Unresolved | Pass · program-shaped | — |
| [Integer partition enumeration](../legacy/mathematics/integer_partitions.cpp) | `generate_partition.cpp` | Unresolved | Pass · program-shaped | — |
| [Matrix exponentiation](../legacy/mathematics/matrix_exponentiation.cpp) | `matmul_logn.cpp` | Unresolved | Pass · program-shaped | [modular_matrix](../include/mathematics/modular_matrix.hpp) |
| [Modular exponentiation](../legacy/mathematics/modular_exponentiation.cpp) | `fast_exponentiation.cpp` | Unresolved | Pass · program-shaped | — |
| [Modular multiplication](../legacy/mathematics/modular_multiplication.cpp) | `mulmod.cpp` | Unresolved | Pass · snippet | — |
| [Möbius function sieve](../legacy/mathematics/mobius_function.cpp) | `mobius.cpp` | Unresolved | Pass · program-shaped | — |

## Geometry

| Algorithm or example | Former filename | Source evidence | GNU syntax | Related maintained API |
| --- | --- | --- | --- | --- |
| [Convex hull by monotone chain](../legacy/geometry/convex_hull.cpp) | `convex_hull.cpp` | Match | Pass · program-shaped | [convex_hull](../include/geometry/convex_hull.hpp) |
| [Largest rectangle in a histogram](../legacy/geometry/histogram_maximum_rectangle.cpp) | `histogram.cpp` | Unresolved | Pass · program-shaped | — |
| [Point-in-polygon classification](../legacy/geometry/point_in_polygon.cpp) | `point_in_polygon.cpp` | Match | Pass · program-shaped | [polygon](../include/geometry/polygon.hpp) |
| [Signed triangle area and orientation](../legacy/geometry/signed_triangle_area.cpp) | `geometry.cpp` | Unresolved | Pass · program-shaped | [segment_intersection](../include/geometry/segment_intersection.hpp) |
| [Tetrahedron volume from edge lengths](../legacy/geometry/tetrahedron_volume.cpp) | `getvol.cpp` | Unresolved | Pass · snippet | — |
| [Union area of two axis-aligned rectangles](../legacy/geometry/rectangle_union_area.cpp) | `rectangle_overlap.cpp` | Unresolved | Pass · program-shaped | [rectangle_union](../include/geometry/rectangle_union.hpp) |

## Dynamic programming

| Algorithm or example | Former filename | Source evidence | GNU syntax | Related maintained API |
| --- | --- | --- | --- | --- |
| [Count equal-sum partitions](../legacy/dynamic-programming/equal_sum_partition_count.cpp) | `subset_sum_counter.cpp` | Unresolved | Pass · program-shaped | — |
| [Edit distance](../legacy/dynamic-programming/edit_distance.cpp) | `editdist.cpp` | Unresolved | Pass · program-shaped | [edit_distance](../include/dynamic-programming/edit_distance.hpp) |
| [Length of the longest increasing subsequence](../legacy/dynamic-programming/longest_increasing_subsequence_length.cpp) | `lis_count.cpp` | Unresolved | Pass · program-shaped | [longest_increasing_subsequence](../include/dynamic-programming/longest_increasing_subsequence.hpp) |
| [Longest common subsequence of three strings](../legacy/dynamic-programming/longest_common_subsequence_three.cpp) | `longest_common_subsequence_three.cpp` | Unresolved | Pass · program-shaped | — |
| [Longest common subsequence reconstruction](../legacy/dynamic-programming/longest_common_subsequence.cpp) | `longest_common_subsequence.cpp` | Unresolved | Pass · program-shaped | [longest_common_subsequence](../include/dynamic-programming/longest_common_subsequence.hpp) |
| [Longest increasing subsequence reconstruction](../legacy/dynamic-programming/longest_increasing_subsequence.cpp) | `lis.cpp` | Unresolved | Pass · snippet | [longest_increasing_subsequence](../include/dynamic-programming/longest_increasing_subsequence.hpp) |
| [Maximum subarray with Kadane's algorithm](../legacy/dynamic-programming/maximum_subarray_kadane.cpp) | `kadane.cpp` | Unresolved | Pass · program-shaped | — |
| [Minimum palindrome partition](../legacy/dynamic-programming/minimum_palindrome_partition.cpp) | `palindrome_split.cpp` | Unresolved | Pass · program-shaped | — |
| [Traveling salesperson with bitmask DP](../legacy/dynamic-programming/traveling_salesperson_bitmask.cpp) | `tsp.cpp` | Unresolved | Pass · program-shaped | — |

## Search

| Algorithm or example | Former filename | Source evidence | GNU syntax | Related maintained API |
| --- | --- | --- | --- | --- |
| [Binary search on a monotone predicate](../legacy/search/binary_search_predicate.cpp) | `binary_search.cpp` | Unresolved | Pass · program-shaped | — |
| [Ternary search on integers](../legacy/search/ternary_search_integer.cpp) | `ternary_search.cpp` | Unresolved | Pass · program-shaped | — |

## Utilities and contest templates

| Algorithm or example | Former filename | Source evidence | GNU syntax | Related maintained API |
| --- | --- | --- | --- | --- |
| [C++ contest template](../legacy/templates/contest_template.cpp) | `template.cpp` | Unresolved | Pass · program-shaped | — |
| [Floor and ceiling lookups in an ordered map](../legacy/utilities/ordered_map_floor_and_ceiling.cpp) | `binary_search_lbd_ubd.cpp` | Unresolved | Pass · program-shaped | — |
| [Generate contest files A.cpp through L.cpp](../legacy/templates/generate_contest_templates.sh) | `generate_templates.sh` | Unresolved | Shell parse passes | — |
| [Gregorian date operations](../legacy/utilities/gregorian_date.cpp) | `date.cpp` | Unresolved | Pass · program-shaped | — |
| [Order-independent hash for an integer pair](../legacy/utilities/unordered_pair_hash.cpp) | `unordered_pair.cpp` | Unresolved | Fails · invalid `std::hash` specialization | — |
| [QWERTY-to-Dvorak text conversion](../legacy/utilities/qwerty_to_dvorak.cpp) | `dvorak.cpp` | Unresolved | Pass · program-shaped | — |
| [Set operations on sorted vectors](../legacy/utilities/sorted_vector_set_operations.cpp) | `setop.cpp` | Unresolved | Pass · snippet | — |
| [Tower of Hanoi simulation](../legacy/utilities/tower_of_hanoi.cpp) | `hanoi.cpp` | Unresolved | Pass · program-shaped | — |

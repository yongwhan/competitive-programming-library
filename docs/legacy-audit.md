# Legacy file audit

Reviewed the 90 root C++ files and the template-generation script from [the historical checkout](https://github.com/yongwhan/competitive-programming-library/tree/fb75b697046b759e229e868114641ffd22b672c3). The first-seen column identifies repository history. A source match does not establish an original author or a reuse grant. See the [source notes](provenance.md) for the comparison snapshots and distribution status.

- **Match** means a distinctive routine, sample, or sustained code overlap was found.
- **Lead** means the attribution, naming or smaller overlaps point to a source family and need more evidence.
- **Unresolved** means no upstream source was confirmed in this audit.
- **GNU syntax** reports `g++-14 -std=gnu++17 -fsyntax-only FILE.cpp` with GNU GCC 14.2.0. For the shell script, it reports `bash -n`. Program-shaped files have a visible `main`. Linking, input behavior, and correctness are outside this census. The last column links to related maintained APIs where available. Check their contracts before migrating.

82 of 90 C++ files passed the syntax census. The script passed Bash parsing.

| Legacy file | First seen | Source evidence | GNU syntax | Related maintained API |
| --- | --- | --- | --- | --- |
| [3d_bit.cpp](../3d_bit.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [articulation_point.cpp](../articulation_point.cpp) | [1b2f232][1b2f232] | Match · Cut-vertex DFS and low-link structure. [CP-Algorithms](https://github.com/cp-algorithms/cp-algorithms/blob/00b7b3fa52cb701bb03fdd29aeee89e19139d55a/src/graph/cutpoints.md) | Pass · program-shaped | [biconnectivity](../include/graphs/biconnectivity.hpp) |
| [bigint.cpp](../bigint.cpp) | [1b2f232][1b2f232] | Match · Near-complete code overlap with a 2019 [BigInt gist fork](https://gist.github.com/syntaxhacker/e3e65ed1e61a06d8ad620cf6dba7d938#file-bigint-cpp). Original author and grant unresolved. | Pass · program-shaped | — |
| [bigop_class.cpp](../bigop_class.cpp) | [1b2f232][1b2f232] | Unresolved · Byte-identical to [bigop_opt_class.cpp](../bigop_opt_class.cpp). | Pass · program-shaped | — |
| [bigop_opt_class.cpp](../bigop_opt_class.cpp) | [1b2f232][1b2f232] | Unresolved · Byte-identical to [bigop_class.cpp](../bigop_class.cpp). | Pass · program-shaped | — |
| [binary_search.cpp](../binary_search.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [binary_search_lbd_ubd.cpp](../binary_search_lbd_ubd.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [binpow.cpp](../binpow.cpp) | [08f71ab][08f71ab] | Lead · The short routine also appears in [CP-Algorithms](https://github.com/cp-algorithms/cp-algorithms/blob/00b7b3fa52cb701bb03fdd29aeee89e19139d55a/src/algebra/binary-exp.md). The shared formulation is too small to confirm origin. | Pass · snippet | — |
| [bit.cpp](../bit.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · snippet | [fenwick_tree](../include/data-structures/fenwick_tree.hpp) |
| [blossom.cpp](../blossom.cpp) | [790b17c][790b17c] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [ch4_02_UVa469.cpp](../ch4_02_UVa469.cpp) | [1b2f232][1b2f232] | Match · Same problem, eight-neighbor flood fill, and driver structure. [CP4 comparison](https://github.com/stevenhalim/cpbook-code/blob/b22431664e67a618660f16c394694a983751ffab/ch4/traversal/UVa00469.cpp) | Pass · program-shaped | — |
| [ch4_03_kruskal_prim.cpp](../ch4_03_kruskal_prim.cpp) | [1b2f232][1b2f232] | Match · Kruskal driver and union-find also shared with the CP companion examples. [CP4 comparison](https://github.com/stevenhalim/cpbook-code/blob/b22431664e67a618660f16c394694a983751ffab/ch4/mst/kruskal.cpp) | Pass · program-shaped | [minimum_spanning_forest](../include/graphs/minimum_spanning_forest.hpp) |
| [ch4_04_bfs.cpp](../ch4_04_bfs.cpp) | [1b2f232][1b2f232] | Match · BFS, parent recovery, and example structure. [CP4 comparison](https://github.com/stevenhalim/cpbook-code/blob/b22431664e67a618660f16c394694a983751ffab/ch4/sssp/bfs.cpp) | Pass · program-shaped | [unweighted_graph](../include/graphs/unweighted_graph.hpp) |
| [ch4_05_dijkstra.cpp](../ch4_05_dijkstra.cpp) | [1b2f232][1b2f232] | Lead · Chapter naming and overlapping Dijkstra driver fragments. [CP4 comparison](https://github.com/stevenhalim/cpbook-code/blob/b22431664e67a618660f16c394694a983751ffab/ch4/sssp/dijkstra.cpp) | Pass · program-shaped | [shortest_paths](../include/graphs/shortest_paths.hpp) |
| [ch4_06_bellman_ford.cpp](../ch4_06_bellman_ford.cpp) | [1b2f232][1b2f232] | Match · Sample input and relaxation structure. [CP4 comparison](https://github.com/stevenhalim/cpbook-code/blob/b22431664e67a618660f16c394694a983751ffab/ch4/sssp/bellman_ford.cpp) | Pass · program-shaped | — |
| [ch4_07_floyd_warshall.cpp](../ch4_07_floyd_warshall.cpp) | [1b2f232][1b2f232] | Match · Figure reference and distance-matrix example. [CP4 comparison](https://github.com/stevenhalim/cpbook-code/blob/b22431664e67a618660f16c394694a983751ffab/ch4/floyd_warshall.cpp) | Pass · program-shaped | — |
| [ch4_08_edmonds_karp.cpp](../ch4_08_edmonds_karp.cpp) | [1b2f232][1b2f232] | Lead · Figure references and UVa 259 indicate the book family. The compared source uses a different implementation. [CP4 comparison](https://github.com/stevenhalim/cpbook-code/blob/b22431664e67a618660f16c394694a983751ffab/ch8/maxflow.cpp) | Fails · undeclared `memset` | [flow_network](../include/graphs/flow_network.hpp) |
| [ch4_09_mcbm.cpp](../ch4_09_mcbm.cpp) | [1b2f232][1b2f232] | Match · Alternating-path and example structure. [CP4 comparison](https://github.com/stevenhalim/cpbook-code/blob/b22431664e67a618660f16c394694a983751ffab/ch4/mcbm.cpp) | Pass · program-shaped | — |
| [convex_hull.cpp](../convex_hull.cpp) | [1b2f232][1b2f232] | Match · Monotone-chain routines. [CP-Algorithms](https://github.com/cp-algorithms/cp-algorithms/blob/00b7b3fa52cb701bb03fdd29aeee89e19139d55a/src/geometry/convex-hull.md) | Pass · program-shaped | [convex_hull](../include/geometry/convex_hull.hpp) |
| [date.cpp](../date.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [dijkstra.cpp](../dijkstra.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | [shortest_paths](../include/graphs/shortest_paths.hpp) |
| [dijkstra_mlogn.cpp](../dijkstra_mlogn.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Fails · undeclared `fin` | [shortest_paths](../include/graphs/shortest_paths.hpp) |
| [dinic.cpp](../dinic.cpp) | [68e3d51][68e3d51] | Match · In-file attribution and matching flow routines. [CP-Algorithms](https://github.com/cp-algorithms/cp-algorithms/blob/00b7b3fa52cb701bb03fdd29aeee89e19139d55a/src/graph/dinic.md) | Pass · program-shaped | [flow_network](../include/graphs/flow_network.hpp) |
| [dvorak.cpp](../dvorak.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [editdist.cpp](../editdist.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [euclid.cpp](../euclid.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [eulerpath.cpp](../eulerpath.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Fails · undeclared `fin` | — |
| [fast_exponentiation.cpp](../fast_exponentiation.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [fft.cpp](../fft.cpp) | [c45a460][c45a460] | Match · Recursive FFT and multiplication routines. [CP-Algorithms](https://github.com/cp-algorithms/cp-algorithms/blob/00b7b3fa52cb701bb03fdd29aeee89e19139d55a/src/algebra/fft.md) | Pass · program-shaped | [convolution](../include/numerical-algorithms/convolution.hpp) |
| [find_cycle_size.cpp](../find_cycle_size.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [fraction.cpp](../fraction.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [generate_partition.cpp](../generate_partition.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [generate_templates.sh](../generate_templates.sh) | [7614dd1][7614dd1] | Unresolved · Local copy script referring to [template.cpp](../template.cpp). | Shell parse passes | — |
| [geometry.cpp](../geometry.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [get_diam_tree.cpp](../get_diam_tree.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [get_tree_diameter.cpp](../get_tree_diameter.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [getvol.cpp](../getvol.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · snippet | — |
| [halim_articulationPointAndBridge.cpp](../halim_articulationPointAndBridge.cpp) | [1b2f232][1b2f232] | Match · Related articulation and bridge traversal with shared routine structure. [CP4 comparison](https://github.com/stevenhalim/cpbook-code/blob/b22431664e67a618660f16c394694a983751ffab/ch4/traversal/articulation.cpp) | Pass · program-shaped | [biconnectivity](../include/graphs/biconnectivity.hpp) |
| [halim_ch4_01_dfs.cpp](../halim_ch4_01_dfs.cpp) | [1b2f232][1b2f232] | Match · Multiple companion routines in one file. Compared against articulation, cyclecheck, and dfs_cc. [CP4 comparison](https://github.com/stevenhalim/cpbook-code/blob/b22431664e67a618660f16c394694a983751ffab/ch4/traversal/articulation.cpp) | Pass · program-shaped | [unweighted_graph](../include/graphs/unweighted_graph.hpp) |
| [halim_fenwicktree.cpp](../halim_fenwicktree.cpp) | [1b2f232][1b2f232] | Lead · Name and textbook demo suggest CP2/CP3-era material. CP4 Fenwick routine differs. [CP4 comparison](https://github.com/stevenhalim/cpbook-code/blob/b22431664e67a618660f16c394694a983751ffab/ch2/ourown/fenwicktree_ds.cpp) | Pass · program-shaped | [fenwick_tree](../include/data-structures/fenwick_tree.hpp) |
| [halim_hierholzer.cpp](../halim_hierholzer.cpp) | [1d5b033][1d5b033] | Match · Long continuous match in the Euler tour routine. [CP4 comparison](https://github.com/stevenhalim/cpbook-code/blob/b22431664e67a618660f16c394694a983751ffab/ch4/hierholzer.cpp) | Pass · snippet | — |
| [halim_scc.cpp](../halim_scc.cpp) | [1b2f232][1b2f232] | Lead · Filename and Tarjan traversal suggest the book family. Exact routine edition unresolved. [CP4 comparison](https://github.com/stevenhalim/cpbook-code/blob/b22431664e67a618660f16c394694a983751ffab/ch4/traversal/UVa11838.cpp) | Pass · program-shaped | [unweighted_graph](../include/graphs/unweighted_graph.hpp) |
| [halim_segmenttree_ds.cpp](../halim_segmenttree_ds.cpp) | [1b2f232][1b2f232] | Match · Long matches in the segment tree and its driver. [CP4 comparison](https://github.com/stevenhalim/cpbook-code/blob/b22431664e67a618660f16c394694a983751ffab/ch2/ourown/segmenttree_ds.cpp) | Pass · program-shaped | [segment_tree](../include/data-structures/segment_tree.hpp) |
| [halim_unionfind.cpp](../halim_unionfind.cpp) | [1b2f232][1b2f232] | Match · Long matches in the union-find class and demonstration. [CP4 comparison](https://github.com/stevenhalim/cpbook-code/blob/b22431664e67a618660f16c394694a983751ffab/ch2/ourown/unionfind_ds.cpp) | Pass · program-shaped | [disjoint_set](../include/data-structures/disjoint_set.hpp) |
| [hanoi.cpp](../hanoi.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [histogram.cpp](../histogram.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [jongman_dijkstra.cpp](../jongman_dijkstra.cpp) | [1b2f232][1b2f232] | Lead · [Jongman Koo archive](https://book.algospot.com/src.html), `src/dijkstra/dijkstra.cpp`. | Pass · program-shaped | [shortest_paths](../include/graphs/shortest_paths.hpp) |
| [jongman_disjointSet.cpp](../jongman_disjointSet.cpp) | [1b2f232][1b2f232] | Match · [Jongman Koo archive](https://book.algospot.com/src.html), `src/mst/mst.cpp`. | Pass · program-shaped | [disjoint_set](../include/data-structures/disjoint_set.hpp) |
| [jongman_fenwick.cpp](../jongman_fenwick.cpp) | [1b2f232][1b2f232] | Match · [Jongman Koo archive](https://book.algospot.com/src.html), `src/fenwick/fenwick.cpp`. | Pass · snippet | [fenwick_tree](../include/data-structures/fenwick_tree.hpp) |
| [jongman_kmp.cpp](../jongman_kmp.cpp) | [1b2f232][1b2f232] | Match · [Jongman Koo archive](https://book.algospot.com/src.html), `src/kmp/kmp.cpp`. | Pass · program-shaped | [pattern_matching](../include/strings/pattern_matching.hpp) |
| [jongman_kruskal.cpp](../jongman_kruskal.cpp) | [1b2f232][1b2f232] | Match · [Jongman Koo archive](https://book.algospot.com/src.html), `src/mst/mst.cpp`. | Pass · program-shaped | [minimum_spanning_forest](../include/graphs/minimum_spanning_forest.hpp) |
| [jongman_rmq.cpp](../jongman_rmq.cpp) | [1b2f232][1b2f232] | Match · [Jongman Koo archive](https://book.algospot.com/src.html), `src/rmq/rmq.cpp`. | Pass · program-shaped | [segment_tree](../include/data-structures/segment_tree.hpp) |
| [jongman_suffixarray.cpp](../jongman_suffixarray.cpp) | [1b2f232][1b2f232] | Match · [Jongman Koo archive](https://book.algospot.com/src.html), `src/sufarray/sufarray.cpp`. | Pass · program-shaped | [suffix_array](../include/strings/suffix_array.hpp) |
| [kadane.cpp](../kadane.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [karatsuba.cpp](../karatsuba.cpp) | [1b2f232][1b2f232] | Lead · [Jongman Koo archive](https://book.algospot.com/src.html), `src/bignum/karatsuba.cpp`. | Pass · program-shaped | — |
| [kmp.cpp](../kmp.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | [pattern_matching](../include/strings/pattern_matching.hpp) |
| [kuhn.cpp](../kuhn.cpp) | [6068b24][6068b24] | Match · Augmenting-path routine. [CP-Algorithms](https://github.com/cp-algorithms/cp-algorithms/blob/00b7b3fa52cb701bb03fdd29aeee89e19139d55a/src/graph/kuhn_maximum_bipartite_matching.md) | Pass · program-shaped | [flow_network](../include/graphs/flow_network.hpp) |
| [lca.cpp](../lca.cpp) | [1b2f232][1b2f232] | Match · Euler walk and segment-tree RMQ routines. [CP-Algorithms](https://github.com/cp-algorithms/cp-algorithms/blob/00b7b3fa52cb701bb03fdd29aeee89e19139d55a/src/graph/lca.md) | Pass · program-shaped | [lowest_common_ancestor](../include/trees/lowest_common_ancestor.hpp) |
| [lis.cpp](../lis.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · snippet | [longest_increasing_subsequence](../include/dynamic-programming/longest_increasing_subsequence.hpp) |
| [lis_count.cpp](../lis_count.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [longest_common_subsequence.cpp](../longest_common_subsequence.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | [longest_common_subsequence](../include/dynamic-programming/longest_common_subsequence.hpp) |
| [longest_common_subsequence_three.cpp](../longest_common_subsequence_three.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [longest_common_substring.cpp](../longest_common_substring.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [manacher.cpp](../manacher.cpp) | [80835bc][80835bc] | Match · Odd-radius and separator conversion routines. [CP-Algorithms](https://github.com/cp-algorithms/cp-algorithms/blob/00b7b3fa52cb701bb03fdd29aeee89e19139d55a/src/string/manacher.md) | Pass · program-shaped | — |
| [math.cpp](../math.cpp) | [1b2f232][1b2f232] | Lead · The totient routine resembles [CP-Algorithms](https://github.com/cp-algorithms/cp-algorithms/blob/00b7b3fa52cb701bb03fdd29aeee89e19139d55a/src/algebra/phi-function.md). The other routines have unresolved origins. | Pass · program-shaped | — |
| [matmul_logn.cpp](../matmul_logn.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [max_matching.cpp](../max_matching.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Fails · undeclared `MAX` | [flow_network](../include/graphs/flow_network.hpp) |
| [maxflow.cpp](../maxflow.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · snippet | [flow_network](../include/graphs/flow_network.hpp) |
| [mobius.cpp](../mobius.cpp) | [fa3ec0d][fa3ec0d] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [mulmod.cpp](../mulmod.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · snippet | — |
| [palindrome_split.cpp](../palindrome_split.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [point_in_polygon.cpp](../point_in_polygon.cpp) | [680352f][680352f] | Match · In-file credit and matching routines in [Kattis source](https://github.com/meysamaghighi/Kattis/blob/6282fdde5807ced4a2219e77d283d63cd85d0438/Point%20in%20Polygon/a.cpp). | Pass · program-shaped | — |
| [pqueue.cpp](../pqueue.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [prefixsuffix.cpp](../prefixsuffix.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [rectangle_overlap.cpp](../rectangle_overlap.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [rmq.cpp](../rmq.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Fails · unqualified `max` | [sparse_table](../include/data-structures/sparse_table.hpp) |
| [scc.cpp](../scc.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | [unweighted_graph](../include/graphs/unweighted_graph.hpp) |
| [segtree.cpp](../segtree.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Fails · undeclared `N` | [segment_tree](../include/data-structures/segment_tree.hpp) |
| [setop.cpp](../setop.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · snippet | — |
| [splay.cpp](../splay.cpp) | [b2609b4][b2609b4] | Unresolved · No source verified in the materials checked. | Pass · snippet | — |
| [subset_sum_counter.cpp](../subset_sum_counter.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [suffix-array.cpp](../suffix-array.cpp) | [1b2f232][1b2f232] | Match · Doubling and counting-sort routines. [CP-Algorithms](https://github.com/cp-algorithms/cp-algorithms/blob/00b7b3fa52cb701bb03fdd29aeee89e19139d55a/src/string/suffix-array.md) | Pass · program-shaped | [suffix_array](../include/strings/suffix_array.hpp) |
| [suffix_automaton.cpp](../suffix_automaton.cpp) | [1b2f232][1b2f232] | Match · Clone and suffix-link construction. [CP-Algorithms](https://github.com/cp-algorithms/cp-algorithms/blob/00b7b3fa52cb701bb03fdd29aeee89e19139d55a/src/string/suffix-automaton.md) | Fails · missing `state::length` | — |
| [template.cpp](../template.cpp) | [7614dd1][7614dd1] | Unresolved · Imported separately from the first bulk commit and used by [generate_templates.sh](../generate_templates.sh). | Pass · program-shaped | — |
| [ternary_search.cpp](../ternary_search.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [tourist_mincostmaxflow.cpp](../tourist_mincostmaxflow.cpp) | [7fa00d8][7fa00d8] | Match · Local comment cites a [Codeforces submission](https://codeforces.com/contest/1913/submission/237747038). The flow core matches [Tourist’s public template](https://github.com/the-tourist/algo/blob/27958d4a249b07f433cba601a4eee4d877f4caf1/flows/mcmf.cpp). | Pass · program-shaped | — |
| [tree.cpp](../tree.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [tsp.cpp](../tsp.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | — |
| [union_find.cpp](../union_find.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Pass · program-shaped | [disjoint_set](../include/data-structures/disjoint_set.hpp) |
| [unordered_pair.cpp](../unordered_pair.cpp) | [1b2f232][1b2f232] | Unresolved · No source verified in the materials checked. | Fails · invalid `std::hash` specialization | — |
| [z_function.cpp](../z_function.cpp) | [1b2f232][1b2f232] | Match · Inclusive-window Z routine also present in the historical Z article family. [CP-Algorithms](https://github.com/cp-algorithms/cp-algorithms/blob/00b7b3fa52cb701bb03fdd29aeee89e19139d55a/src/string/main_lorentz.md) | Pass · program-shaped | [pattern_matching](../include/strings/pattern_matching.hpp) |

[08f71ab]: https://github.com/yongwhan/competitive-programming-library/commit/08f71ab16f1eb73546b0f71dfd8bd4a8ab7416cf
[1b2f232]: https://github.com/yongwhan/competitive-programming-library/commit/1b2f232ffe07b1ec3fdf42c3a7cd15f8ffb65126
[1d5b033]: https://github.com/yongwhan/competitive-programming-library/commit/1d5b0334a35412ec9e46a3686a6baeff9530def4
[6068b24]: https://github.com/yongwhan/competitive-programming-library/commit/6068b24980d6b1251a4701cae3b145e2bda113dd
[680352f]: https://github.com/yongwhan/competitive-programming-library/commit/680352fc8245107d4dd94e16d8065d98ed4c6594
[68e3d51]: https://github.com/yongwhan/competitive-programming-library/commit/68e3d51e7e5b640c76a3d65c12ff5d57adf7b0f9
[7614dd1]: https://github.com/yongwhan/competitive-programming-library/commit/7614dd1b897de9d67c7c576ec27012a231b0ac43
[790b17c]: https://github.com/yongwhan/competitive-programming-library/commit/790b17c72df09860f6091fa2a871d24c7c603397
[7fa00d8]: https://github.com/yongwhan/competitive-programming-library/commit/7fa00d8a1bb80f8a7600ac23030baf23fdb2d3a8
[80835bc]: https://github.com/yongwhan/competitive-programming-library/commit/80835bc30db20d73f1a34228acc586c7c489a9ab
[b2609b4]: https://github.com/yongwhan/competitive-programming-library/commit/b2609b48f44ca8799b438e476a3deea95f5895b4
[c45a460]: https://github.com/yongwhan/competitive-programming-library/commit/c45a4604792609396c1573c4bb0a3c43ef1dfc17
[fa3ec0d]: https://github.com/yongwhan/competitive-programming-library/commit/fa3ec0d5069639cb660855b8c575a675790df0ea

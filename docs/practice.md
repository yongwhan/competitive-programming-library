# Pick an algorithm and submit it

The [structured practice tracks](practice-tracks.md) give you three sequenced problems per topic, with worked solutions and tested submissions.

Use zero-based indices in library calls. Convert one-based judge input at the boundary of your solution. Check the [contracts and complexities](headers.md) before choosing a header. The [verification and submission catalog](verification.md) lists all available problem IDs and their test evidence.

| Contest task | Start here | Practice |
| --- | --- | --- |
| Connect vertices as edges arrive | [DisjointSet](../include/data-structures/disjoint_set.hpp) and the [Unionfind adapter](../examples/library-checker/unionfind.cpp) | [Library Checker Unionfind](https://judge.yosupo.jp/problem/unionfind) |
| Temporarily merge components and undo merges | [RollbackDisjointSet](../include/data-structures/rollback_disjoint_set.hpp) and the [persistent union-find adapter](../examples/library-checker/persistent_unionfind.cpp). Save a snapshot on entry to each branch and roll back when leaving it. | [Library Checker Persistent Unionfind](https://judge.yosupo.jp/problem/persistent_unionfind) can be solved offline by traversing the version tree |
| Apply affine updates and query range aggregates | [LazySegmentTree](../include/data-structures/lazy_segment_tree.hpp), the [worked example](#affine-updates-and-range-sums), and [affine-sum adapter](../examples/library-checker/range_affine_range_sum.cpp) | [Library Checker Range Affine Range Sum](https://judge.yosupo.jp/problem/range_affine_range_sum) |
| Multiply polynomials modulo an integer | [convolve_mod](../include/numerical-algorithms/modular_convolution.hpp), the [dice example](#exact-modular-convolution), and adapters for [998244353](../examples/library-checker/convolution_mod.cpp) and [1000000007](../examples/library-checker/convolution_mod_1000000007.cpp) | [Library Checker Convolution](https://judge.yosupo.jp/problem/convolution_mod), [Convolution mod 1,000,000,007](https://judge.yosupo.jp/problem/convolution_mod_1000000007) |
| Query an immutable range minimum | [StaticRangeMinimum](../include/data-structures/static_range_minimum.hpp) with linear storage, as in the [Static RMQ adapter](../examples/library-checker/staticrmq.cpp) | [Library Checker Static RMQ](https://judge.yosupo.jp/problem/staticrmq) |
| Add to an interval and query its sum | [RangeAddSum](../include/data-structures/range_add_sum.hpp) and the [AOJ adapter](../examples/judges/range_add_range_sum.cpp). Convert the judge's one-based inclusive range to a zero-based half-open interval. | [AOJ RSQ and RAQ](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DSL_2_G) |
| Find the best order for prerequisites | [Topological order](../include/graphs/unweighted_graph.hpp) and the [Course Schedule adapter](../examples/judges/course_schedule.cpp) | [CSES Course Schedule](https://cses.fi/problemset/task/1679/) |
| Return a maximum-length route in a DAG | [DAG longest path](reference/graphs/unweighted_graph.md) and the [Longest Flight Route adapter](../examples/judges/cses_longest_flight_route.cpp) | [CSES Longest Flight Route](https://cses.fi/problemset/task/1680/) |
| Find groups of mutually reachable vertices | [Strongly connected components](../include/graphs/unweighted_graph.hpp) and the [SCC adapter](../examples/library-checker/scc.cpp) | [Library Checker SCC](https://judge.yosupo.jp/problem/scc) |
| Connect as cheaply as possible | [Minimum spanning forest](../include/graphs/minimum_spanning_forest.hpp) and the [Road Reparation adapter](../examples/judges/road_reparation.cpp). Check the component count when a single tree is required. | [CSES Road Reparation](https://cses.fi/problemset/task/1675/) |
| Query ancestors or distances on a tree | [LowestCommonAncestor](../include/trees/lowest_common_ancestor.hpp) and the [LCA adapter](../examples/library-checker/lca.cpp) | [Library Checker LCA](https://judge.yosupo.jp/problem/lca) |
| Update vertices and query a tree path or subtree | [HeavyLight](../include/trees/heavy_light.hpp) plus a Fenwick or segment tree, with [path](../examples/library-checker/vertex_add_path_sum.cpp) and [subtree](../examples/library-checker/vertex_add_subtree_sum.cpp) adapters | [Vertex Add Path Sum](https://judge.yosupo.jp/problem/vertex_add_path_sum), [Vertex Add Subtree Sum](https://judge.yosupo.jp/problem/vertex_add_subtree_sum) |
| Find bridge-free components or vertex blocks | [Biconnectivity](../include/graphs/biconnectivity.hpp), with [edge](../examples/library-checker/two_edge_connected_components.cpp) and [vertex](../examples/library-checker/biconnected_components.cpp) adapters | [Two-Edge-Connected Components](https://judge.yosupo.jp/problem/two_edge_connected_components), [Biconnected Components](https://judge.yosupo.jp/problem/biconnected_components) |
| Update one position and sum a range | [Fenwick](../include/data-structures/fenwick_tree.hpp) and the [Point Add Range Sum adapter](../examples/library-checker/point_add_range_sum.cpp) | [Point Add Range Sum](https://judge.yosupo.jp/problem/point_add_range_sum) |
| Select or count values in a fixed subarray | [Wavelet matrix](reference/data-structures/wavelet_matrix.md) | [Range Kth Smallest](https://judge.yosupo.jp/problem/range_kth_smallest) |
| Follow one successor per vertex | [Functional graph](reference/graphs/functional_graph.md) | [Planets Queries I](verification.md#cses-planets-queries-i), [Planets Queries II](verification.md#cses-planets-queries-ii), and [Planets Cycles](verification.md#cses-planets-cycles) |
| Count components as edges come and go | [Offline dynamic connectivity](reference/graphs/offline_dynamic_connectivity.md) | [CSES Dynamic Connectivity](https://cses.fi/problemset/task/2133/) |
| Find the closest two points | [Closest pair](reference/geometry/closest_pair.md) | [Closest Pair of Points](https://judge.yosupo.jp/problem/closest_pair) |
| Count divisors for many bounded values | [Prime sieve](reference/mathematics/prime_sieve.md) | [Counting Divisors](https://cses.fi/problemset/task/1713/) |
| Count combinations modulo a prime | [Prime binomial](reference/mathematics/prime_binomial.md) | [Binomial Coefficient (Prime Mod)](https://judge.yosupo.jp/problem/binomial_coefficient_prime_mod) |
| Find the best value under a capacity | [0/1 knapsack](reference/dynamic-programming/knapsack.md) | [Book Shop](https://cses.fi/problemset/task/1158/) |
| Sort all suffixes of a string | [Suffix array](../include/strings/suffix_array.hpp) and the [suffix array adapter](../examples/library-checker/suffixarray.cpp) | [Suffix Array](https://judge.yosupo.jp/problem/suffixarray) |
| Match one pattern, including overlaps | [KMP](../include/strings/pattern_matching.hpp) and the [String Matching adapter](../examples/judges/string_matching.cpp) | [CSES String Matching](https://cses.fi/problemset/task/1753/) |
| Compare every suffix to the text's prefix | [Z-function](../include/strings/pattern_matching.hpp) and the [Z Algorithm adapter](../examples/library-checker/zalgorithm.cpp) | [Library Checker Z Algorithm](https://judge.yosupo.jp/problem/zalgorithm) |
| Reconstruct a strictly increasing subsequence | [LIS](../include/dynamic-programming/longest_increasing_subsequence.hpp) and the [reconstruction adapter](../examples/library-checker/longest_increasing_subsequence.cpp) | [Library Checker Longest Increasing Subsequence](https://judge.yosupo.jp/problem/longest_increasing_subsequence) |
| Choose a Boolean assignment under pairwise clauses | [TwoSat](../include/graphs/two_sat.hpp), the [scheduling walkthrough](#2-sat-schedule), and the [DIMACS adapter](../examples/library-checker/two_sat.cpp) | [Library Checker 2 Sat](https://judge.yosupo.jp/problem/two_sat) |
| Route required supply at minimum cost | [MinCostFlow](../include/graphs/min_cost_flow.hpp), the [shipping walkthrough](#minimum-cost-shipping), and the [minimum-cost b-flow adapter](../examples/library-checker/min_cost_b_flow.cpp) | [Library Checker Minimum Cost b-flow](https://judge.yosupo.jp/problem/min_cost_b_flow) |
| Find a max flow or extract a cut | [FlowNetwork](../include/graphs/flow_network.hpp) and the [Download Speed adapter](../examples/judges/download_speed.cpp). With unit capacities, see the [matching example](../examples/bipartite_matching.cpp). | [CSES Download Speed](https://cses.fi/problemset/task/1694/), then [Police Chase](https://cses.fi/problemset/task/1695/) |
| Answer arbitrary pair distance queries | [Floyd–Warshall](reference/graphs/floyd_warshall.md) | [CSES Shortest Routes II](https://cses.fi/problemset/task/1672/) |
| Split friends into two teams | [Bipartite coloring](reference/graphs/bipartite_coloring.md) | [CSES Building Teams](https://cses.fi/problemset/task/1668/) |
| Find routes with negative edge costs | [Bellman–Ford](reference/graphs/bellman_ford.md) distinguishes unreachable destinations and vertices affected by reachable negative cycles. | [AOJ Single Source Shortest Path](verification.md#shortest-path-negative-edges) |
| Match many patterns in one text | [Aho–Corasick](reference/strings/aho_corasick.md) builds failure links once and counts overlapping matches. | [Library Checker Aho Corasick](verification.md#aho-corasick) |
| Maximize the number of disjoint bipartite pairs | [Hopcroft–Karp](reference/graphs/hopcroft_karp.md) returns the matched partner on each side. | [Library Checker Matching on Bipartite Graph](verification.md#bipartitematching) |
| Count paths of a target length in a tree | [Centroid decomposition](reference/trees/centroid_decomposition.md) combines depths across distinct branches. | [CSES Fixed-Length Paths I](verification.md#fixed-length-paths) |
| Fold immutable ranges with an associative operation | [Disjoint sparse table](reference/data-structures/disjoint_sparse_table.md) combines two disjoint pieces in their original order. | [Library Checker Static Range Sum](verification.md#static-range-sum) |
| Maintain a changing ordered set with ranks | [Splay tree](reference/data-structures/splay_tree.md) tracks subtree sizes to support rank and selection. | [Library Checker Ordered Set](verification.md#ordered-set) |
| Fold a forest path as edges change | [Link-cut tree](reference/trees/link_cut_tree.md) exposes paths and supports linking and cutting. | [Library Checker Dynamic Tree Vertex Add Path Sum](verification.md#dynamic-tree-vertex-add-path-sum) |
| Add weights to sparse points and query rectangles | [2D Fenwick tree](reference/data-structures/fenwick_tree_2d.md) compresses each bucket using the update sites. | [Library Checker Point Add Rectangle Sum](verification.md#point-add-rectangle-sum) |
| Edit and reverse parts of a sequence | [Implicit treap](reference/data-structures/implicit_treap.md) uses subtree sizes to isolate ranges. | [Library Checker Range Reverse Range Sum](verification.md#range-reverse-range-sum) · [CSES Cut and Paste](verification.md#cut-and-paste) · [SPOJ Robotic Sort](verification.md#robotic-sort) |
| Apply affine updates while editing a sequence | [Implicit treap](reference/data-structures/implicit_treap.md) updates half-open ranges between edits. | [Library Checker Dynamic Sequence Range Affine Range Sum](verification.md#dynamic-sequence-range-affine-range-sum) |
| Apply affine updates while changing a forest | [Link-cut tree](reference/trees/link_cut_tree.md) updates the vertices on an exposed path. | [Luogu Tree II](verification.md#tree-path-affine-sum) |
| Add progressions to sequence ranges | [Implicit treap](reference/data-structures/implicit_treap.md) shifts a tag when pushing it into a child. | [CSES Polynomial Queries](verification.md#polynomial-queries) |
| Assign an ordered progression along a tree path | [Link-cut tree](reference/trees/link_cut_tree.md) interprets tags from the path’s first endpoint. | [IPSC 2016 Heavy Snowfall](verification.md#heavy-snowfall) |
| Find the vertices every route from a source must pass through | [Dominator tree](reference/graphs/dominator_tree.md) computes each reachable vertex’s immediate dominator. | [Library Checker Dominator Tree](verification.md#dominatortree) |
| Find a maximum matching in a graph with odd cycles | [Blossom matching](reference/graphs/blossom_matching.md) contracts alternating odd cycles during augmenting-path search. | [Library Checker Matching on General Graph](verification.md#general-matching) |
| Answer many minimum cut queries in one undirected graph | [Gomory–Hu tree](reference/graphs/gomory_hu_tree.md) reduces pairwise cuts to path minima. | [Luogu P4897](verification.md#gomory-hu-min-cut) |
| Assign each row a distinct column at minimum cost | [Hungarian assignment](reference/graphs/hungarian_assignment.md) returns both an assignment and its dual potentials, and can reuse the solution as rows arrive. | [Library Checker Assignment Problem](verification.md#assignment) |
| Recover routes from integral flow | [Flow decomposition](reference/graphs/flow_decomposition.md) returns source-to-sink paths and cycles by original arc index. | [CSES Distinct Routes](verification.md#distinct-routes) |
| Traverse every edge exactly once | [Eulerian traversal](reference/graphs/eulerian_trail.md) checks degrees and follows edge IDs through loops and parallel edges. | [Library Checker Eulerian Trail](verification.md#eulerian-trail-directed) |
| Find LCAs while a rooted forest changes | [Link-cut tree](reference/trees/link_cut_tree.md) links roots below new parents and detaches subtrees. | [SPOJ DYNALCA](verification.md#dynamic-lca) |

## Affine updates and range sums

Start with `[1, 2, 3, 4]`. Apply `2x + 1` on `[0, 3)` to get `[3, 5, 7, 4]`. Assign 8 on `[1, 4)` by applying `0x + 8`. The resulting array is `[3, 8, 8, 8]` and the sum on `[1, 3)` is 16.

Represent an update as `(a, b)`, meaning `a*x + b`. On a segment of length `k`, it turns a sum `S` into `a*S + b*k`. If the older action is `(a, b)` and the newer action is `(c, d)`, their composition is `(c*a, c*b + d)`. That order makes a newer assignment replace the earlier value.

The example then replaces index zero with 5 and prints a total of 29. The judge adapter uses the same three callbacks with arithmetic modulo 998244353.

```sh
c++ -std=c++17 -Iinclude examples/lazy_segment_tree_affine.cpp -o /tmp/cp-lazy
/tmp/cp-lazy
```

## Exact modular convolution

Represent a die with faces 1, 2, and 3 by `[0, 1, 1, 1]`. Multiplying this polynomial by itself counts the ordered outcomes of two rolls. The coefficients at indices 2 through 6 are `1, 2, 3, 2, 1`. Pass the modulus as a third argument to `convolve_mod`; the example uses 1,000,000,007.

For large products, the implementation uses a number-theoretic transform under friendly primes. With other moduli it combines three residue vectors using the Chinese remainder theorem. The length and coefficient limits ensure those residues determine each integer coefficient before reduction to the requested modulus. [Convolution reference](https://cp-algorithms.com/algebra/fft.html#multiplication-with-arbitrary-modulus)

```sh
c++ -std=c++17 -Iinclude examples/modular_convolution_dice.cpp -o /tmp/cp-dice
/tmp/cp-dice
```

## 2-SAT schedule

Schedule activities A, B, and C in either the morning or afternoon. Use one variable per activity, with true meaning morning. A and B need different slots, A and C cannot both be in the morning, and A must be in the morning.

| Rule | Clauses |
| --- | --- |
| A and B use different slots | `a ∨ b` and `¬a ∨ ¬b` |
| A and C cannot both be in the morning | `¬a ∨ ¬c` |
| A must be in the morning | `a ∨ a` |

The first two clauses for A and B rule out both being in the afternoon and both being in the morning, respectively. Forcing A into the morning then forces B and C into the afternoon. In C++, call `add_clause` for clauses with two literals and `force` for the unit clause.

```sh
c++ -std=c++17 -Iinclude examples/two_sat_schedule.cpp -o /tmp/cp-two-sat
/tmp/cp-two-sat
```

The program prints A in the morning, B in the afternoon, and C in the afternoon. Adding `force(b)` would make the instance infeasible. The solver implements each clause `a ∨ b` as implications `¬a → b` and `¬b → a`. A variable and its negation in the same strongly connected component imply a contradiction. [2-SAT reference](https://cp-algorithms.com/graph/2SAT.html)

## Minimum-cost shipping

Ship exactly three units from a warehouse to a customer. The warehouse-to-depot and depot-to-customer arcs each carry up to two units at cost one per unit for each leg. The direct arc carries up to three units at cost five per unit.

Call `send_exact(warehouse, customer, 3)`. The minimum is two units through the depot at cost two per unit and one direct unit at cost five, for a total cost of nine. The arc IDs returned by `add_arc` index the flows in the result. For multiple supply and demand vertices or arcs with lower bounds, pass a signed supply vector to `solve`. Positive entries denote supply and negative entries denote demand.

```sh
c++ -std=c++17 -Iinclude examples/min_cost_shipping.cpp -o /tmp/cp-shipping
/tmp/cp-shipping
```

Use an exact-flow request when the value is fixed. For a minimum-cost maximum-flow task with zero lower bounds, find the maximum value with `FlowNetwork` first, then solve for that value with `send_exact`. The solver uses cost scaling and can also improve the total through bounded negative-cost circulations. [Network Flow Algorithms, cost scaling](https://www.cs.cornell.edu/~eva/Network.Flow.Algorithms.pdf)

## Export a submission

To export one complete solution, use its ID from the [catalog](verification.md). Omit the ID to export the whole catalog.

```sh
python3 tools/catalog.py export /tmp/cp-submissions shortest_path
c++ -std=c++17 -O2 /tmp/cp-submissions/shortest_path.cpp -o /tmp/shortest-path
/tmp/shortest-path < tests/fixtures/shortest_path.in
```

The generated `.cpp` includes the required library code and the MIT notice. The ZIP produced by the packaging workflow also contains these files under `submissions/`.

## Bundle your own solution

Write a normal `.cpp` with a `main` and include your chosen headers using their paths relative to `include/`. Put quoted library includes at file scope outside conditional blocks. The bundler follows maintained dependencies and includes the MIT notice.

```sh
python3 tools/bundle.py --source examples/library-checker/lca.cpp -o /tmp/submit.cpp
c++ -std=c++17 -O2 /tmp/submit.cpp -o /tmp/submit
/tmp/submit < tests/fixtures/lca.in
```

Upload `submit.cpp` to a C++17 judge. The shipped adapters are exercised against local input and output fixtures by `tests/run.sh`.

## Run the upstream cases

All cataloged submissions run against local fixtures. Library Checker entries also run against the pinned upstream suite in CI. This command set also generates the official inputs and reference outputs and checks each bundled solution against the upstream checker.

```sh
git clone https://github.com/yosupo06/library-checker-problems.git /tmp/library-checker-problems
git -C /tmp/library-checker-problems checkout 3fa0e478c1440b8cf2c0c119a49c3bca70b1cfb8
CXX=g++ bash tools/verify_judge.sh /tmp/library-checker-problems
```

Pass a category such as `tree` as the second argument to run a subset. On macOS, set `CXX` to a GNU GCC executable if the default compiler lacks the upstream GNU headers. The generator writes cases and executables to its checkout.

To verify your own source for one problem, use the [contest CLI judge command](contest.md#verify-with-a-judge-checker).

## Read more

- Derivations and variants for data structures, graphs, and strings. [CP-Algorithms](https://cp-algorithms.com/)
- Curated explanations, difficulty levels, and practice progression. [USACO Guide](https://usaco.guide/)

## Replay independent adapters and published AOJ cases

For submissions labeled **Semantic oracle**, compile the standalone adapter and run the corresponding small independent model. The suite uses deterministic seeds and compares exact answer tokens or validates a witness, such as any valid prerequisite order. A failure reports the seed, case number, input, and output.

```sh
python3 tools/catalog.py export /tmp/cp-submissions cses_dynamic_connectivity
c++ -std=c++17 -O2 /tmp/cp-submissions/cses_dynamic_connectivity.cpp -o /tmp/cp-dynamic
python3 tests/check_adapter_oracle.py cses_dynamic_connectivity /tmp/cp-dynamic --seed 80881 --cases 48
```

The command below downloads the checksum-pinned Aizu Online Judge cases for LCS, range add and sum, and shortest paths with negative edges. It runs the same bundled C++17 adapters shipped in the ZIP. Aizu publishes ten complete range-update cases and twelve truncated previews. The independent model also covers 100,000 operations with 64-bit answers.

```sh
python3 tests/verify_contest_data.py --bundled-only /tmp/cp-aoj-data
```

[AOJ Longest Common Subsequence](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_10_C) · [AOJ RSQ and RAQ](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DSL_2_G) · [AOJ Single Source Shortest Path](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_1_B)

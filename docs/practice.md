# Pick an algorithm and submit it

Use zero-based indices in library calls. Convert one-based judge input at the boundary of your solution. Check the [contracts and complexities](headers.md) before choosing a header.

| Contest task | Start here | Practice |
| --- | --- | --- |
| Connect vertices as edges arrive | [DisjointSet](../include/data-structures/disjoint_set.hpp) and the [Unionfind adapter](../examples/library-checker/unionfind.cpp) | [Library Checker Unionfind](https://judge.yosupo.jp/problem/unionfind) |
| Temporarily merge components and undo merges | [RollbackDisjointSet](../include/data-structures/rollback_disjoint_set.hpp). Save a snapshot before adding temporary edges and roll back to it when leaving that branch. | [Library Checker Persistent Unionfind](https://judge.yosupo.jp/problem/persistent_unionfind) can be solved offline by traversing the version tree |
| Query an immutable range minimum | [SparseTable](../include/data-structures/sparse_table.hpp) with minimum as the combiner, as in the [Static RMQ adapter](../examples/library-checker/staticrmq.cpp) | [Library Checker Static RMQ](https://judge.yosupo.jp/problem/staticrmq) |
| Add to an interval and query its sum | [RangeAddSum](../include/data-structures/range_add_sum.hpp). Use the same half-open interval for an update and its corresponding query. | [CSES Range Updates and Sums](https://cses.fi/problemset/task/1735/) adds range assignment as a follow-on exercise |
| Find the best order for prerequisites | [Topological order](../include/graphs/unweighted_graph.hpp) | [CSES Course Schedule](https://cses.fi/problemset/task/1679/) |
| Find groups of mutually reachable vertices | [Strongly connected components](../include/graphs/unweighted_graph.hpp) and the [SCC adapter](../examples/library-checker/scc.cpp) | [Library Checker SCC](https://judge.yosupo.jp/problem/scc) |
| Connect as cheaply as possible | [Minimum spanning forest](../include/graphs/minimum_spanning_forest.hpp). Check the component count when a single tree is required. | [CSES Road Reparation](https://cses.fi/problemset/task/1675/) |
| Query ancestors or distances on a tree | [LowestCommonAncestor](../include/trees/lowest_common_ancestor.hpp) and the [LCA adapter](../examples/library-checker/lca.cpp) | [Library Checker LCA](https://judge.yosupo.jp/problem/lca) |
| Update vertices and query a tree path or subtree | [HeavyLight](../include/trees/heavy_light.hpp) plus a Fenwick or segment tree, with [path](../examples/library-checker/vertex_add_path_sum.cpp) and [subtree](../examples/library-checker/vertex_add_subtree_sum.cpp) adapters | [Vertex Add Path Sum](https://judge.yosupo.jp/problem/vertex_add_path_sum), [Vertex Add Subtree Sum](https://judge.yosupo.jp/problem/vertex_add_subtree_sum) |
| Find bridge-free components or vertex blocks | [Biconnectivity](../include/graphs/biconnectivity.hpp), with [edge](../examples/library-checker/two_edge_connected_components.cpp) and [vertex](../examples/library-checker/biconnected_components.cpp) adapters | [Two-Edge-Connected Components](https://judge.yosupo.jp/problem/two_edge_connected_components), [Biconnected Components](https://judge.yosupo.jp/problem/biconnected_components) |
| Update one position and sum a range | [Fenwick](../include/data-structures/fenwick_tree.hpp) and the [Point Add Range Sum adapter](../examples/library-checker/point_add_range_sum.cpp) | [Point Add Range Sum](https://judge.yosupo.jp/problem/point_add_range_sum) |
| Sort all suffixes of a string | [Suffix array](../include/strings/suffix_array.hpp) and the [suffix array adapter](../examples/library-checker/suffixarray.cpp) | [Suffix Array](https://judge.yosupo.jp/problem/suffixarray) |
| Match one pattern, including overlaps | [KMP](../include/strings/pattern_matching.hpp) | [CSES String Matching](https://cses.fi/problemset/task/1753/) |
| Compare every suffix to the text's prefix | [Z-function](../include/strings/pattern_matching.hpp) and the [Z Algorithm adapter](../examples/library-checker/zalgorithm.cpp) | [Library Checker Z Algorithm](https://judge.yosupo.jp/problem/zalgorithm) |
| Reconstruct a strictly increasing subsequence | [LIS](../include/dynamic-programming/longest_increasing_subsequence.hpp) and the [reconstruction adapter](../examples/library-checker/longest_increasing_subsequence.cpp) | [Library Checker Longest Increasing Subsequence](https://judge.yosupo.jp/problem/longest_increasing_subsequence) |
| Find a max flow or extract a cut | [FlowNetwork](../include/graphs/flow_network.hpp). With unit capacities, see the [matching example](../examples/bipartite_matching.cpp). | [CSES Download Speed](https://cses.fi/problemset/task/1694/), then [Police Chase](https://cses.fi/problemset/task/1695/) |

## Bundle a submission

Write a normal `.cpp` with a `main` and include your chosen headers using their paths relative to `include/`. Put quoted library includes at file scope outside conditional blocks. The bundler follows maintained dependencies and includes the MIT notice.

```sh
python3 tools/bundle.py --source examples/library-checker/lca.cpp -o /tmp/submit.cpp
c++ -std=c++17 -O2 /tmp/submit.cpp -o /tmp/submit
/tmp/submit < tests/fixtures/lca.in
```

Upload `submit.cpp` to a C++17 judge. The shipped adapters are exercised against local input and output fixtures by `tests/run.sh`.

## Run the upstream cases

The normal test suite checks the bundled adapters against local fixtures. This command set also generates the official inputs and reference outputs and checks each bundled solution against the upstream checker.

```sh
git clone https://github.com/yosupo06/library-checker-problems.git /tmp/library-checker-problems
git -C /tmp/library-checker-problems checkout 3fa0e478c1440b8cf2c0c119a49c3bca70b1cfb8
CXX=g++ bash tools/verify_judge.sh /tmp/library-checker-problems
```

Pass a category such as `tree` as the second argument to run a subset. On macOS, set `CXX` to a GNU GCC executable if the default compiler lacks the upstream GNU headers. The generator writes cases and executables to its checkout.

## Read more

- Derivations and variants for data structures, graphs, and strings. [CP-Algorithms](https://cp-algorithms.com/)
- Curated explanations, difficulty levels, and practice progression. [USACO Guide](https://usaco.guide/)

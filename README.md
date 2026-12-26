# Competitive Programming Library

C++ reference implementations and contest snippets for data structures, graphs, strings, geometry, and dynamic programming. I use this collection to look up an approach, check how it works, and adapt it to a problem's constraints.

## Find an algorithm

| Area | Starting points |
| --- | --- |
| Data structures | [Fenwick tree](bit.cpp), [disjoint sets](union_find.cpp), [segment tree](segtree.cpp) |
| Graphs and trees | [Strongly connected components](scc.cpp), [maximum flow](maxflow.cpp), [lowest common ancestor](lca.cpp) |
| Strings | [KMP](kmp.cpp), [suffix array](suffix-array.cpp), [Z-function](z_function.cpp) |
| Mathematics and numerics | [Euclid](euclid.cpp), [FFT](fft.cpp), [matrix exponentiation](matmul_logn.cpp) |
| Geometry | [Convex hull](convex_hull.cpp), [point in polygon](point_in_polygon.cpp) |
| Dynamic programming | [Edit distance](editdist.cpp), [longest increasing subsequence](lis.cpp), [subset sums](subset_sum_counter.cpp) |

[Browse the complete algorithm index](docs/index.md).

## Reusable headers

The `include/` directory contains self-contained C++17 components. Include a header with `-Iinclude`.

- [Disjoint set](include/data-structures/disjoint_set.hpp) supports union, connectivity, and component size in amortized near-constant time.
- [Fenwick tree](include/data-structures/fenwick_tree.hpp) supports point updates and half-open range sums in logarithmic time.

Try the [connectivity example](examples/dynamic_connectivity.cpp):

```sh
c++ -std=c++17 -Iinclude examples/dynamic_connectivity.cpp -o /tmp/cp-connectivity
/tmp/cp-connectivity
```

The output is `true` then `false`. To time a fixed workload of balanced unions and connectivity queries, use the [disjoint set benchmark](benchmarks/disjoint_set.cpp):

```sh
c++ -O3 -std=c++17 -Iinclude benchmarks/disjoint_set.cpp -o /tmp/cp-benchmark
/tmp/cp-benchmark
```

## Run a historical example

This disjoint-set example uses the standalone program in [union_find.cpp](union_find.cpp). A line beginning with `0` joins two elements. A line beginning with `1` asks whether they are connected.

```sh
g++ -std=gnu++17 union_find.cpp -o /tmp/cp-union-find
printf '4 5\n1 1 2\n0 1 2\n0 2 3\n1 1 3\n1 1 4\n' | /tmp/cp-union-find
```

The answers are `NO`, `YES`, and `NO`. Run `bash tests/smoke.sh` to check the reusable headers, this example, and the KMP demonstration. Set `CXX` if GNU GCC is installed under a versioned binary name.

Entries have different input conventions and dependencies. Some have a `main` function and some require caller-provided data or helpers. Check the source before combining snippets. See [source notes](docs/provenance.md) for known attributions and review status.

[Teaching material](https://github.com/yongwhan/competitive-learning) · [Practice solutions](https://github.com/yongwhan/competitive-programming-solutions)

# Competitive Programming Library

C++ reference implementations and contest snippets for data structures, graphs, strings, geometry, and dynamic programming. Start with the C++17 release for runnable examples, or use the historical index to find the older standalone programs.

## Quickstart

[Download the MIT-licensed v1.0.0 release](https://github.com/yongwhan/competitive-programming-library/releases/tag/v1.0.0).

The [header guide](docs/headers.md) covers all seven areas and records complexity and input contracts. The library includes segment and Fenwick trees, disjoint sets, shortest paths, maximum flow, suffix arrays, binomial coefficients, convex hulls, longest common subsequences, and FFT convolution.

Try the [connectivity example](examples/dynamic_connectivity.cpp) on its own:

```sh
c++ -std=c++17 -Iinclude examples/dynamic_connectivity.cpp -o /tmp/cp-connectivity
/tmp/cp-connectivity
```

The output is `true` then `false`. [See the GCC and Clang checks and the legacy smoke tests](https://github.com/yongwhan/competitive-programming-library/actions/workflows/verify.yml) or [report a failing case](CONTRIBUTING.md).

Run the test suite and both [examples](examples/) with:

```sh
CXX=c++ tests/run.sh
```

To time a fixed workload of balanced unions and connectivity queries, use the [disjoint set benchmark](benchmarks/disjoint_set.cpp):

```sh
c++ -O3 -std=c++17 -Iinclude benchmarks/disjoint_set.cpp -o /tmp/cp-benchmark
/tmp/cp-benchmark
```

### License

The [MIT license](LICENSES/MIT.txt) applies to the newly written C++17 headers, their examples, benchmark, tests, and release documentation. The original root-level snippets retain their existing terms. See the [source notes](docs/provenance.md) for attribution and review status.

## Historical reference index

| Area | Starting points |
| --- | --- |
| Data structures | [Fenwick tree](bit.cpp), [disjoint sets](union_find.cpp), [segment tree](segtree.cpp) |
| Graphs and trees | [Strongly connected components](scc.cpp), [maximum flow](maxflow.cpp), [lowest common ancestor](lca.cpp) |
| Strings | [KMP](kmp.cpp), [suffix array](suffix-array.cpp), [Z-function](z_function.cpp) |
| Mathematics and numerics | [Euclid](euclid.cpp), [FFT](fft.cpp), [matrix exponentiation](matmul_logn.cpp) |
| Geometry | [Convex hull](convex_hull.cpp), [point in polygon](point_in_polygon.cpp) |
| Dynamic programming | [Edit distance](editdist.cpp), [longest increasing subsequence](lis.cpp), [subset sums](subset_sum_counter.cpp) |

[Browse the complete algorithm index](docs/index.md).

## Run a historical example

This disjoint-set example uses the standalone program in [union_find.cpp](union_find.cpp). A line beginning with `0` joins two elements. A line beginning with `1` asks whether they are connected.

```sh
g++ -std=gnu++17 union_find.cpp -o /tmp/cp-union-find
printf '4 5\n1 1 2\n0 1 2\n0 2 3\n1 1 3\n1 1 4\n' | /tmp/cp-union-find
```

The answers are `NO`, `YES`, and `NO`. Run `bash tests/smoke.sh` to check this example, the historical KMP demonstration, and the original data-structure tests. The C++17 release suite uses `tests/run.sh`. Set `CXX` if GNU GCC is installed under a versioned binary name.

Entries have different input conventions and dependencies. Some have a `main` function and some require caller-provided data or helpers. Check the source before combining snippets. See [source notes](docs/provenance.md) for known attributions and review status.

[Teaching material](https://github.com/yongwhan/competitive-learning) · [Practice solutions](https://github.com/yongwhan/competitive-programming-solutions)

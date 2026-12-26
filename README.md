# Competitive Programming Library v1.0.0

A portable, header-only C++17 library with ten implementations across seven areas.

- **Data structures** · Disjoint set, Fenwick tree, segment tree
- **Graphs** · Dijkstra shortest paths, Dinic maximum flow
- **Strings** · Suffix array
- **Mathematics** · Exact binomial coefficients with overflow detection
- **Geometry** · Convex hull
- **Dynamic programming** · Longest common subsequence length
- **Numerical algorithms** · FFT convolution

Start with the [header guide](docs/headers.md) for complexity, indexing conventions, and input limits. To use a header, add `include/` to your compiler's include path.

```sh
c++ -std=c++17 -Iinclude examples/dynamic_connectivity.cpp -o /tmp/cp-connectivity
/tmp/cp-connectivity
CXX=c++ tests/run.sh
```

The [bipartite matching example](examples/bipartite_matching.cpp) models matching as a flow network. The [benchmark](benchmarks/disjoint_set.cpp) measures balanced unions and connectivity queries over one million elements.

```sh
c++ -O3 -std=c++17 -Iinclude benchmarks/disjoint_set.cpp -o /tmp/cp-benchmark
/tmp/cp-benchmark
```

The contents of this release are available under the [MIT license](LICENSE). [SOURCE_COMMIT](SOURCE_COMMIT) identifies the development snapshot. The [historical collection](https://github.com/yongwhan/competitive-programming-library/tree/master) is available on the default branch with its own source notes.

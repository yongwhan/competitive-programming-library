# Competitive Programming Library

C++ reference implementations and contest snippets for data structures, graphs, strings, geometry, and dynamic programming. Start with the C++17 release for runnable examples, or use the historical index to find the older standalone programs.

## Quickstart

[Download the latest release](https://github.com/yongwhan/competitive-programming-library/releases/latest). Choose the `cp-library` ZIP in Assets for the maintained MIT-licensed library.

Use the [header guide](docs/headers.md) to pick a data structure or algorithm and check its complexity and input contract. The [practice guide](docs/practice.md) pairs common contest tasks with headers, runnable submissions, and problems.

Compile the [connectivity example](examples/dynamic_connectivity.cpp) with any supported C++17 compiler.

```sh
c++ -std=c++17 -Iinclude examples/dynamic_connectivity.cpp -o /tmp/cp-connectivity
/tmp/cp-connectivity
```

The output is `true` then `false`. To create a single-file submission from this checkout, use Python 3.

```sh
python3 tools/bundle.py --source examples/library-checker/lca.cpp -o /tmp/submit.cpp
c++ -std=c++17 -O2 /tmp/submit.cpp -o /tmp/submit
```

Use `python3 tools/bundle.py --all -o /tmp/cp.hpp` for one header containing the whole library, or `python3 tools/package.py /tmp/cp-library.zip` for the maintained source distribution. CI also [builds the ZIP](https://github.com/yongwhan/competitive-programming-library/actions/workflows/verify.yml) on each run.

Run all maintained checks with `CXX=c++ tests/run.sh`. See [Contributing](CONTRIBUTING.md) to report a failing case.

Run the [benchmarks](benchmarks/README.md) for disjoint sets, heavy-light paths, biconnectivity, lazy ranges, and suffix arrays.

```sh
BENCH_REPETITIONS=3 bash benchmarks/run.sh
```

The [practice guide](docs/practice.md) also includes instructions for reproducing CI's upstream Library Checker runs.

## Directory layout

| Path | Contents |
| --- | --- |
| `include/` | Public C++17 headers grouped by topic |
| `examples/`, `examples/library-checker/` | Runnable examples and standalone judge adapters |
| `tests/`, `benchmarks/` | Verification, fixtures, and reproducible workloads |
| `tools/`, `docs/` | Submission and packaging tools, API guidance, and source notes |
| Root-level C++ files | Historical snippets at their published paths |

The release ZIP follows the maintained layout above and adds the generated `cp.hpp` at its root.

### License

The [MIT license](LICENSES/MIT.txt) applies to the newly written C++17 headers, their examples, benchmark, tests, and release documentation. The original root-level snippets retain their existing terms. See the [source notes](docs/provenance.md) and [per-file inventory](docs/legacy-audit.md) for attribution and review status.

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

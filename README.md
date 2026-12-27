# Competitive Programming Library

C++ reference implementations and contest snippets for data structures, graphs, strings, geometry, and dynamic programming. Start with the C++17 release for runnable examples, or use the historical index to find the older standalone programs.

## Quickstart

[Download the latest tagged ZIP and PDFs](https://github.com/yongwhan/competitive-programming-library/releases/latest). See the [release and verification guide](docs/releases.md) for the assets, compatibility, and checks.
For the current branch, [download the ZIP from a successful verification run](https://github.com/yongwhan/competitive-programming-library/actions/workflows/verify.yml) while signed in to GitHub, or build a ZIP from your checkout.

Use the [selection guide](docs/choose.md) to pick an algorithm from its operations. Check complexity and input contracts in the [header guide](docs/headers.md). Follow the [structured practice tracks](docs/practice-tracks.md) for worked problems in increasing difficulty or use the [practice guide](docs/practice.md) to look up individual algorithms.

The [verification and submission catalog](docs/verification.md) maps every public header to named regression tests and complete judge solutions. Export all standalone submissions with `python3 tools/catalog.py export /tmp/cp-submissions`.

Use the [contest CLI](docs/contest.md) to find matching headers and check a standalone submission against its fixture. Open the [offline contest reference](docs/codebook.md) to search APIs, copy complete C++ headers, and print selected entries.

Use the [compact ICPC booklet](docs/codebook.md#compact-icpc-booklet) for a 25-page print reference with complete selected headers, an index, and A4 or US Letter sizing.

```sh
python3 tools/contest.py find palindrome
python3 tools/contest.py check enumerate_palindromes --output /tmp/submit.cpp
python3 tools/contest.py check --source main.cpp --case sample.in sample.out --output /tmp/submit.cpp
```

Follow the [learning paths and self-checks](docs/learning-path.md) to see which track to try next.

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

Install the [VS Code snippets](docs/editor.md) to insert a header and its dependencies with a prefix such as `cp-wavelet-matrix`.

Use `python3 tools/bundle.py --all -o /tmp/cp.hpp` for one header containing the whole library, or `python3 tools/package.py /tmp/cp-library.zip` for the maintained source distribution. CI also [builds the ZIP](https://github.com/yongwhan/competitive-programming-library/actions/workflows/verify.yml) on each run.

For CMake projects, use the [CMake target and installation guide](docs/cmake.md).

Run all maintained checks with `CXX=c++ tests/run.sh`. For one header, use `CXX=c++ tests/run.sh --header data-structures/static_range_minimum.hpp`. See [Contributing](CONTRIBUTING.md) to report a failing case.

Run the [benchmarks](benchmarks/README.md) for disjoint sets, heavy-light paths, biconnectivity, lazy ranges, and suffix arrays.

```sh
BENCH_REPETITIONS=3 bash benchmarks/run.sh
```

The [practice guide](docs/practice.md) also includes instructions for reproducing CI's upstream Library Checker runs.

## Directory layout

| Path | Contents |
| --- | --- |
| `include/` | Public C++17 headers grouped by topic |
| `examples/` | Worked examples and judge adapters for Library Checker, CSES, AOJ, AtCoder, and UVa |
| `tests/`, `benchmarks/` | Verification, fixtures, and reproducible workloads |
| `tools/`, `docs/` | Submission and packaging tools, API guidance, and source notes |
| [`legacy/`](legacy/) | Historical snippets and contest templates, grouped by topic |

The packaging tool adds the generated `cp.hpp` at the root of the ZIP and prebundled judge solutions under `submissions/`.

### License

The [MIT license](LICENSES/MIT.txt) applies to the newly written C++17 headers, their examples, benchmark, tests, and release documentation. The historical snippets under `legacy/` retain their existing terms. See the [source notes](docs/provenance.md) and [per-file inventory](docs/legacy-audit.md) for attribution and review status.

## Historical snippets

Browse the [algorithm index](docs/index.md) for descriptive names, topic folders, and a lookup from the former root filenames. The [v1.1.0 source tree](https://github.com/yongwhan/competitive-programming-library/tree/v1.1.0) provides the earlier paths.

## Run a historical example

This disjoint-set example uses the standalone program in [the disjoint-set program](legacy/data-structures/disjoint_set.cpp). A line beginning with `0` joins two elements. A line beginning with `1` asks whether they are connected.

```sh
g++ -std=gnu++17 legacy/data-structures/disjoint_set.cpp -o /tmp/cp-union-find
printf '4 5\n1 1 2\n0 1 2\n0 2 3\n1 1 3\n1 1 4\n' | /tmp/cp-union-find
```

The answers are `NO`, `YES`, and `NO`. Run `bash tests/smoke.sh` to check this example, the historical KMP demonstration, and the original data-structure tests. The C++17 release suite uses `tests/run.sh`. Set `CXX` if GNU GCC is installed under a versioned binary name.

Entries have different input conventions and dependencies. Some have a `main` function and some require caller-provided data or helpers. Check the source before combining snippets. See [source notes](docs/provenance.md) for known attributions and review status.

[Teaching material](https://github.com/yongwhan/competitive-learning) · [Practice solutions](https://github.com/yongwhan/competitive-programming-solutions)

# C++17 contest reference

From an extracted release or checkout of Competitive Programming Library.

## Compact ICPC booklet

For a linear reading order, use the [general booklet's plain-text C++ source](https://yongwhan.github.io/competitive-programming-library/downloads/icpc-source.hpp) or the [geometry booklet's plain-text C++ source](https://yongwhan.github.io/competitive-programming-library/downloads/icpc-geometry-source.hpp). Both files list the printed implementations in dependency order. The [header index](headers.md) links to searchable text guides for the maintained APIs. For an offline index, open `codebook.html` from the library ZIP. The print PDFs use a compact multi-column layout and have no document tags.

Get the A4 or US Letter booklet and its matching C++ source from the [online codebook](https://yongwhan.github.io/competitive-programming-library/). Downloads publish after the full verification run on the default branch passes. [Tagged releases](https://github.com/yongwhan/competitive-programming-library/releases) contain earlier snapshots.

The general booklet fits 98 implementations and an index into 25 pages. Page 2 groups disjoint set union, Fenwick, static minimum, lowest common ancestor, and minimum enclosing circle as typing starters. It includes 0–1 BFS and knapsack alongside the graph, matching, range, string, and geometry routines. Use the [geometry profile](icpc-geometry-profile.json) for exact minimum-circle boundary predicates, Delaunay triangulation, 3D convex hull, polyhedron volume, spherical distance, Minkowski sum, convex polygon distance, and the supporting numerical routines. Both profiles have their own exact printed source. The index shows the first page of each listing, and an asterisk marks general-profile listings checked by pinned Library Checker cases.

To build locally, install ReportLab in a Python environment and run:

```sh
python3 -m pip install reportlab==4.4.10
python3 tools/icpc_reference.py /tmp/icpc-a4.pdf --source-output /tmp/icpc-source.hpp
python3 tools/icpc_reference.py /tmp/icpc-letter.pdf --paper letter
python3 tools/icpc_reference.py /tmp/icpc-geometry.pdf --profile docs/icpc-geometry-profile.json
```

The index gives the shared C++ includes and opens `namespace cp`. Type that preamble, add named dependencies before an implementation that uses them, and close the namespace before `main`. Code uses 7.6-point text on 8.7-point lines. The formatter prefers wider columns for long graph and tree sections. Where needed, selected pages use four columns at the same code size and pitch. The formatter prefers wider columns for Hungarian assignment, general weighted matching, 3D convex hull, and Delaunay triangulation where the page budget allows. Dense pages use tighter source-line wrapping and narrower gutters at the same code size and pitch. The page margin is 18 points (one quarter inch). Dependency notes give the listing title and page number. A tighter index and less space around listing notes and line numbers make room for more code. The gutter marks display wraps and gives line numbers from the source of that particular implementation.

Practice with the [paper transcription drills](paper-practice.md) to check hand-typed code against local fixtures or a semantic checker.

The matching `icpc-source.hpp` contains the printed implementations with dependencies in compile order. Use it as a standalone header. The compact variants share names with the full APIs and may support fewer operations. Each compact section states its operations and input limits.

- The starter page uses `FT::sum(r)` for the prefix `[0,r)` and `RMQ::get(l,r)` for a nonempty range minimum. Subtract two prefixes for a range sum. Use the maintained sparse table for other idempotent folds.
- The paper `LCA::get(a,b)` uses iterative preorder and a range minimum on the parents between the queried vertices. Use the maintained binary-lifting implementation for distance, kth ancestor, and path jumps.
- The paper circle returns approximate center and radius using a recursion bounded by three support points and calculations relative to the first support point. Use the geometry booklet or maintained header for exact integer boundary classification. CI compares the rendered approximation with the maintained exact-support implementation on seeded and targeted degeneracy cases.
- Strongly connected components has a standalone listing. Its IDs are in topological order, and 2-SAT uses the same listing.
- The paper flow network uses iterative Dinic with per-call limits and source-side cut reachability. The maintained API also exposes original arc handles.
- If you already typed Dinic, the right-mate listing solves matching on a unit network and extracts the saturated left-to-right arcs. It uses O(V+E) extra residual storage and O((V+E) sqrt(V)) time. For a matching-only submission, the standalone iterative Hopcroft–Karp listing gives both mate arrays without building the residual network.
- Use successive shortest paths for source-to-sink min-cost flow. The separate cost-scaling listing handles supplies, lower bounds, and negative-cost circulations.
- The paper closest-pair routine sweeps in x order and keeps the original point indices. Both variants handle duplicate points.

CI compiles the exact exported code from both profiles and runs a local fixture adapter per printed entry. The general profile submits its registered print adapters to the pinned Library Checker generators and checkers. The geometry profile supplies the source for the published contest dataset checks. The exact printed real solver and simplex are checked on published ICPC data, and the polygon queries, intersections, and circle tangents are checked on Aizu Online Judge data. The 3D hull runs both World Finals Omnicircumnavigation judge datasets. Polyhedron volume is checked against the total piece volumes from the published Xuzhou Regional Polycut dataset. Spherical distance is checked on AOJ 0177. The polygon centroid is tested on CodeContests cases for Codeforces 975E, and the clipping routine runs the published AOJ CGL_4_C dataset. Polygon union area runs the published ICPC ECNA Abstract Art cases. Half-plane intersection runs AOJ 1283. Minkowski sum runs published CodeContests cases for Codeforces 87E. Convex polygon distance runs the AOJ CGL_2_D segment special case and randomized polygon comparisons. The line–circle, circumcircle, incircle, and circle-overlap listings run the published AOJ CGL_7_D, CGL_7_C, CGL_7_B, and CGL_7_I datasets. Run `python3 tests/verify_contest_data.py /tmp/icpc-contest-data` to reproduce those checks. The print-specific variants live in `print/`. A compact maintained implementation can be checked and printed directly from `include/`.

Copy [the profile](icpc-profile.json) and pass `--profile path/to/profile.json` to change the selection. A string selects the maintained header. An object specifies upstream judge IDs and a printed note. It selects the compact header in `print/` by default. Set `"source": "maintained"` to judge-check and print the maintained header. Mark short listings with `"typing_first": true` to collect them at the front. The renderer requires the starters to fit entirely on the first code page. The shared preamble imports standard names inside the booklet’s namespace. It also prints repeated vector aliases and the helpers `REP(i,n)` for zero-based loops and `ALL(x)` for iterator pairs when a listing uses them. Pass a stable container to `ALL` and a bound without side effects to `REP`. The transcription comparison reports these declarations as setup. The generator rejects missing dependencies and profiles over 25 pages, including the index.

## Searchable offline codebook

The library ZIP built from a checkout includes `codebook.html`. Open it in a browser to search by
algorithm name, operation, or judge problem. The best matches appear above the topic sections. You can also paste a problem URL or enter a supported judge problem ID, such as CGL_7_C. Try a specific operation such as “circle through three points,” or an algorithm name with an incomplete word or a single typo.
Filter to portable headers or to entries with Library Checker evidence. A judge URL filters each result to the matching
problem. Each adapter links to its standalone C++ and primary fixture pair. The hosted codebook serves these files from
the verified ZIP for the displayed commit. The offline codebook reads them directly from the extracted ZIP.
For interactive tasks, the downloads are judge data and the expected outcome. Use the [contest CLI](contest.md)
to replay the dialogue. Each header entry includes the API,
a short example, a standalone copy of that example, and a standalone header. Compile the standalone
example directly with `c++ -std=c++17 example.cpp` and compare its output to the displayed result.
Use **Link to this search** to bookmark a query together with the portability and upstream filters. The hosted codebook loads a standalone source preview when you open it. Each preview also has a direct download. The offline ZIP includes all source inline, so search and copy work without a server. To print a subset, filter
the entries, open the source blocks you want to include, and use your browser’s print dialog.

Generate a fresh codebook with its offline downloads from a checkout with Python 3.

```sh
python3 tools/package.py /tmp/cp-library.zip
python3 -m zipfile -e /tmp/cp-library.zip /tmp/cp-codebook
# Open /tmp/cp-codebook/codebook.html
```

## Practice choosing an algorithm

Open **Algorithm practice** in the hosted or offline codebook. Twenty-two exercises across range queries,
connectivity, shortest paths, strings, dynamic programming, integer geometry, and trees ask you to choose an
algorithm from the constraints. Each choice has feedback. The worked answer gives a correctness
argument and links to the corresponding guide and checked judge problem. The reference solution is
collapsed separately for a first attempt.

In the core guides, read **When to choose it**, **Worked proof**, and **Counterexample** under
**Correctness and edge cases**. Follow **Checked exercises** to apply the idea, then run the local
check to test the fixed cases, including any `.lesson` examples from the guides, and any available
generated cases.

Solved counts are stored by the current browser when storage is available. The questions, feedback,
and worked answers are in the HTML. Extract the full ZIP to open the fixture files and reference
submissions offline.

## Choose a structure

| Problem shape | Header and entry point | Time per operation |
| --- | --- | --- |
| Incremental components | `disjoint_set.hpp` · `DisjointSet::unite`, `connected` | Amortized near constant |
| Point add, range sum | `fenwick_tree.hpp` · `FenwickTree::add`, `range_sum` | Logarithmic |
| First threshold crossing, point replacement | `segment_tree.hpp` · `max_right`, `min_left`, `set` | Logarithmic |
| Range updates and sums or ordered folds | `lazy_segment_tree.hpp` · `apply`, `fold` | Logarithmic |
| Branching array versions | `persistent_lazy_segment_tree.hpp` · `apply`, `copy_range`, `fold` | Logarithmic |
| Immutable range minimum | `sparse_table.hpp` · `fold` | Constant after preprocessing |
| Kth smallest in an immutable subarray | `wavelet_matrix.hpp` · `kth` | Logarithmic in distinct keys |
| Additive shortest paths, nonnegative weights | `shortest_paths.hpp` · `shortest_paths` | `O(V+E log(E+1))` total |
| Rooted directed spanning tree | `directed_arborescence.hpp` · `minimum_arborescence` | `O((V+E) log(V+E+1))` total |
| Distance interval with vertex updates, fixed tree | `tree_distance_sums.hpp` · `add`, `sum` | Logarithmic squared |
| Dynamic forest and path aggregates | `link_cut_tree.hpp` · `link`, `cut`, `path_fold` | Amortized logarithmic |
| Many patterns against fixed lowercase text | `suffix_automaton.hpp` · `count_occurrences` | Linear in pattern length |
| Pair weights grouped by AND, OR, or XOR | `bitwise_convolution.hpp` · `bitwise_convolution` | `O(n log(n+1))` total |

Use the [header guide](headers.md) to get topic directories, signatures, and exact requirements.

## Find, bundle, and verify

```sh
python3 tools/contest.py find first value at least
python3 tools/contest.py check atcoder_segment_tree --source main.cpp --output submit.cpp
python3 tools/contest.py judge bipartitematching --upstream /path/to/checkers --source main.cpp
```

The last command uses the upstream checker for problems with multiple valid outputs. Omit `--source` to check a shipped adapter.

## Patterns to keep handy

**First element at least a threshold from index `start`.** Use a max tree with `numeric_limits<int>::lowest()` as the identity. Under the AtCoder problem's nonnegative input contract the predicate accepts that identity.

```cpp
const auto end = tree.max_right(start, [threshold](int mx) {
    return mx < threshold;
});
```

If the returned boundary is `n`, the threshold was never reached. For inclusive one-based input `[l,r]`, pass zero-based `[l-1,r)`.

**Branching versions.** Save a root handle per logical array and assign a new handle on edit.

```cpp
roots.push_back(roots[k]);                         // Copy a logical array
roots[k] = tree.apply(roots[k], begin, end, tag);   // Edit one version
auto sum = tree.fold(roots[k], begin, end);         // Read without allocating nodes
```

**Ordered folds and updates.** Keep left and right operands in traversal order. For a lazy tag, `compose(newer, older)` applies the older action first. Affine sum mapping is `scale * sum + shift * length`.

**Tree distances.** Use zero for inactive and one for active vertices. Add the difference when a vertex changes state. For an exact distance `d`, query `sum(vertex, d, d+1)`.

**Last checks.** Try a singleton, an empty half-open interval, and an unreachable vertex where relevant. Budget for maximum-sized intermediates and all saved versions. [Selection guide](choose.md) · [Verification catalog](verification.md)

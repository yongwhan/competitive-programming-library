# Benchmarks

Run `BENCH_REPETITIONS=3 CXX=c++ bash benchmarks/run.sh`. The runner compiles with C++17 and `-O3`, reports each repetition and exits with an error if a workload fails its correctness check. Compare medians of runs on the same machine with the same compiler and flags. CI checks results and records timings in the job log.

| Workload | What the timer covers | Result check |
| --- | --- | --- |
| Disjoint set | Balanced unions and connectivity queries for 1,000,000 vertices | Every vertex is connected to vertex zero |
| Fenwick tree | Build 200,000 frequencies by linear construction and point updates, then run 200,000 seeded rank queries by tree descent and binary search over prefix sums | Both methods return the same positions and frequency total |
| Biconnectivity | 100,000 triangles linked by bridges | Expected articulation, bridge, block, and edge-component counts |
| Heavy-light decomposition | Build a 262,143-vertex complete binary tree's decomposition, then enumerate 250,000 seeded paths | Path lengths agree with a parent-walk reference |
| Lazy range-add/range-sum | 250,000 seeded update/query pairs over 200,000 elements | Final total and query checksum agree with a difference-array sweep |
| Suffix array and LCP | Suffix order and adjacent LCPs for 250,000 bytes per input (equal, periodic, random binary, and random bytes), timed separately | Suffix order on all workloads and exact prefix lengths on equal bytes |

The inputs and expected values are prepared outside the timed sections. The DSU and lazy range benchmarks time operations on constructed objects. Heavy-light reports construction and queries separately.

## Contest-scale time and memory

Run each checked workload in a fresh process to capture its peak resident set size. This measurement is supported on macOS and Linux.

```sh
CXX=c++ python3 benchmarks/measure.py --repetitions 3
CXX=c++ python3 benchmarks/measure.py --repetitions 3 flow
```

The reported elapsed time covers input construction, algorithm execution, and result checking inside the workload. The compiler, flags, and OS are printed before the results. Peak RSS includes the process and input storage, and excludes compilation.

| Workload | Input | Result check |
| --- | --- | --- |
| `boundary` | 200,000 values, 100,000 point replacements, 100,000 threshold queries | Every threshold maps to a known position in the untouched half |
| `text-index` | 100,000 seeded binary characters and 500,000 single-character queries | Counts match a direct count of the text |
| `xor` | Two arrays of 2²⁰ values, one a scaled impulse | The answer equals a scaled XOR-index permutation |
| `flow` | 100,000 parallel two-edge routes between distinct terminals | Max flow equals the sum of the smaller capacities and the sink is unreachable in the residual network |
| `dense-apsp` | 500 vertices with every pair joined by a road | Every distance matches the known cost along the adjacent-vertex chain |
| `dynamic-tree` | 100,000 vertices in a chain and 50,000 cut, link, and query rounds | Reversed attachment preserves the full path sum |

These are repeatable workload shapes. Dense or adversarial inputs can have different costs.

## Contest workflow

```sh
python3 benchmarks/contest_workflow.py
python3 benchmarks/contest_workflow.py --baseline /path/to/previous/checkout
```

The workflow probe first reports top-one, top-three, and missed results on 28 queries. It then checks thirteen statement-style search phrases for the intended header and judge adapter, exports the submissions, and runs their fixtures. It times lookup separately from bundling, compilation, and fixture execution. Use `--search-only` to skip the submission builds. The optional `--baseline` reports the same metrics on an earlier checkout. With `--repetitions 3 --json workflow.json`, both checkouts run on alternating orders and the report preserves each query’s lookup rank, lookup time, checked build time, and the median by stage. The fixed prompts are a regression workload and include queries for newly added features. Use these measurements for tool latency and discoverability. Human solution-writing time depends on the problem and contestant.

## Compare a baseline

```sh
CXX=clang++ python3 benchmarks/measure.py --repetitions 5 --json /tmp/baseline.json
CXX=clang++ python3 benchmarks/measure.py --repetitions 5 --baseline /tmp/baseline.json --max-ratio 2
```

Use an idle host with matching OS, CPU, compiler and flags. The comparison checks both median process elapsed time and peak RSS. Run the baseline command on the reference revision and keep that JSON. The CI workload checks results and records observations. A baseline gate belongs on matching hardware. The measured workloads also include the following inputs.

| Workload | Input | Result check |
| --- | --- | --- |
| `wide-bfs` | 400,000 vertices in a broad binary tree plus an isolated vertex | Every recorded BFS layer has its expected depth |
| `collinear-hull` | 300,000 shuffled collinear points with duplicates | Exactly the two endpoints survive |
| `periodic-suffixes` | 400,000 alternating bytes | Suffix offsets and all LCPs follow the known periodic formula |
| `equal-rmq` | 500,000 equal entries, one million queries | Every suffix reports its first index and every prefix reports the common value |
| `deep-flow` | 150,000 links with parallel forward edges and reverse edges | The middle cut has capacity five and its two sides are separated in the residual graph |
| `long-shared-prefixes` | Two 200,000-byte runs of the same letter followed by distinct separators | Every suffix rank and adjacent common-prefix length follows a closed-form pattern |
| `cocircular-grid` | 22,500 translated lattice points shuffled with seed 12809 | Euler counts match a grid triangulation and its unit edges contain a spanning tree |
| `dominated-dijkstra` | 200,000 vertices with expensive direct routes and a cheaper unit-cost chain | All distances equal the vertex index after the heap discards obsolete routes |
| `duplicate-matching` | 100,000 vertices per side and 200,000 parallel candidate edges targeting half of the right side | Matching saturates exactly the reachable half and every mate is a valid edge |
| `persistent-histories` | 200,000 entries and 100,000 range edits branching from the same tagged root | Every root has the closed-form total and leaves the original and shared parent intact |

## Booklet lookup and transcription estimate

Use matching A4 or Letter copies and the exact generated source for each profile.

```sh
python3 benchmarks/booklet_workflow.py \
  --before /tmp/old.pdf /tmp/old.hpp --after /tmp/new.pdf /tmp/new.hpp \
  --kactl /path/to/kactl --json /tmp/booklet-comparison.json
```

Use `--before-v140` when the baseline is the published v1.40.0 general booklet. Current printed source records each listing's dependencies in comments. The KACTL option follows local includes from the provided checkout.

Add `--require-shorter-than-kactl` to require a strict win on the common workload and preserve every listing in the baseline source. Against KACTL at `9e037d40fb003cc5cf3d2db6c54c13bca2ff83e4`, the compact general booklet keeps 98 listings and 30 of 31 tasks. Its 28 shared tasks take 18,079 code characters including setup and deduplicated dependencies, down from 18,793 at `acebbe5`. KACTL takes 18,136. The matching measurement uses the right-mate routine that shares Dinic with max flow. The booklet also retains standalone Hopcroft–Karp for a matching-only submission.

The default workload covers 31 tasks in range queries, graphs, trees, strings, geometry, numerical algorithms, and DP. Use `--workload original` to reproduce the starter comparison. The script reads the general booklet's index and KACTL's body listing headings. Quoted include references do not count as listings. The candidate must retain the baseline's task coverage.

Totals use the tasks present in every edition. They include the selected routine bodies and count each shared dependency once. Setup declarations and macros are reported separately. The LCA task selects the standalone LCA listing when the index has one. The tree path task uses the shared heavy-path layout. A listing can support more operations than the task needs. When available, the 2D Fenwick task measures the core accepting dense row indices, as KACTL does. The sparse wrapper still compresses both axes and validates update sites. The benchmark uses the standalone source-to-sink min-cost flow listing when available and the general bounded-flow listing in older editions. The Euler trail task uses the edge-indexed adjacency routine when available. Its input includes the start vertex, as in KACTL. The vertex-block task uses the adjacency-level decomposition when available. The tree-path task uses the unordered range layout, as KACTL does. The diameter task uses the convex-hull input contract, as KACTL does. The 2-SAT task uses batch clauses when that listing is available. The suffix task uses the combined suffix array and adjacent LCP listing when available. This version uses comparison doubling, and the separate radix-sorted version remains in the booklet. Both character counts exclude comments and whitespace. The fixed-rate typing estimate omits lookup and typo correction.

## Search relevance

```sh
python3 benchmarks/search_relevance.py --baseline /path/to/earlier-checkout --json /tmp/search.json
python3 benchmarks/search_relevance.py --baseline /path/to/earlier-checkout \
  --queries benchmarks/search_holdout.json
```

The main set contains the prior evaluation queries, contest descriptions, incomplete names and typos, and unrelated searches. It can be used when tuning the catalog. The holdout was written after the first ranking pass. It exposed misses that led to the concept-matching fallback. The final evaluation was written after that fallback was frozen. Read its per-query results with `--verbose`. Empty expected lists are negative controls and should return no matches. The median and p95 include starting the Python process and loading the index. Use `--repetitions 5` for paired latency samples. The benchmark alternates which edition runs first. This measures lookup behavior. A timed trial would need contestants.


Use `--queries benchmarks/search_post_publication.json` to reproduce the fresh operation and exact-URL check. Score the fixed prompts before tuning; use the existing regression sets for subsequent iteration. The [paper and digital trial protocol](../docs/paper-practice.md#compare-paper-and-digital-lookup) measures contestant timings separately.

The release holdout in `search_release_holdout.json` was frozen before the six-miss
lookup fix. Run `python3 tests/check_codebook.py --require-node` to compare the
CLI with the generated codebook's visible and ranked results in all four
portable and upstream filter combinations. The check reports top-three relevance
separately from parity. The contest regression set in
`search_contest_regressions.json` adds problem URLs, operation descriptions,
and negative controls discovered during the library audit.

## Advanced polynomial operations

```sh
c++ -std=c++17 -O3 -Iinclude benchmarks/advanced_polynomials.cpp -o /tmp/cp-polynomials
/tmp/cp-polynomials 131072
```

Composition is compared with convolution-based Horner evaluation using the same modular convolution at two smaller sizes. The baseline checkout has no public composition API. The scale test times dense composition, reversion, square root, Taylor shift, and quotient/remainder. It checks composition in both orders, squares the returned root, negates the Taylor shift, and reconstructs the dividend. Input construction and validation are outside the timing. The default workload in `benchmarks/run.sh` uses 16,384 coefficients for the scale test.

To reproduce the faster lookup comparison against the merged PR #75 checkout, pass
`--queries benchmarks/search_fresh_evaluation.json --repetitions 5`. Use
`--queries benchmarks/search_fresh_holdout.json` for the untuned follow-up set.

### Compiler and input comparisons

CI records three trials per workload on GCC and Clang. Open the benchmark artifacts for the source commit, flags, machine, elapsed times, peak RSS, and per-workload medians. Compare baseline and candidate runs on the same runner or local machine with the same compiler and flags. The CI compiler results are separate series because runner hardware can vary.

- `random-suffixes` checks the permutation and adjacent ordering of 400,000 seeded random bytes. Compare it with `periodic-suffixes` when changing the suffix sorter.
- `grid-manhattan-mst` connects a shuffled 400 × 500 lattice. A spanning tree needs exactly 199,999 unit-length edges. The check also verifies that every edge joins previously separate components.

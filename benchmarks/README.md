# Benchmarks

Run `BENCH_REPETITIONS=3 CXX=c++ bash benchmarks/run.sh`. The runner compiles with C++17 and `-O3`, reports each repetition and exits with an error if a workload fails its correctness check. Compare medians of runs on the same machine with the same compiler and flags. CI checks results and records timings in the job log.

| Workload | What the timer covers | Result check |
| --- | --- | --- |
| Disjoint set | Balanced unions and connectivity queries for 1,000,000 vertices | Every vertex is connected to vertex zero |
| Biconnectivity | 100,000 triangles linked by bridges | Expected articulation, bridge, block, and edge-component counts |
| Heavy-light decomposition | Build a 262,143-vertex complete binary tree's decomposition, then enumerate 250,000 seeded paths | Path lengths agree with a parent-walk reference |
| Lazy range-add/range-sum | 250,000 seeded update/query pairs over 200,000 elements | Final total and query checksum agree with a difference-array sweep |
| Suffix array and LCP | Suffix order and adjacent LCPs for 250,000 bytes per input (equal, periodic, random binary, and random bytes), timed separately | Suffix order on all workloads and exact prefix lengths on equal bytes |

The inputs and expected values are prepared outside the timed sections. The DSU and lazy range benchmarks time operations on constructed objects. Heavy-light reports construction and queries separately.

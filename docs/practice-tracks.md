# Structured practice tracks

Use the [learning paths and self-checks](learning-path.md) to choose a starting point. Pick a topic and solve its three problems in order. Read the judge statement and try the problem first. Use the worked solution to check your approach, then run the standalone submission against its fixture. Each step links to the judge, adapter source, and test evidence through the submission catalog.

Start with **Algorithm practice** in the [codebook](https://yongwhan.github.io/competitive-programming-library/).
Its seven topics give feedback on the technique you choose before you open the corresponding checked problem.

| Track | Apply | Choose | Combine |
| --- | --- | --- | --- |
| [Prefix sums and two pointers](practice-tracks/prefix-sums.md) | Static prefix sums | Positive subarray sums | Signed subarray sums |
| [Greedy interval scheduling](practice-tracks/scheduling.md) | Select movies | Allocate rooms | Schedule multiple viewers |
| [Directed cycles and components](practice-tracks/directed-components.md) | Recover a cycle | Find SCCs | Optimize on the component DAG |
| [Range queries](practice-tracks/range-queries.md) | Static minimum | Point updates and range sums | Affine updates and range sums |
| [Static range order and frequency](practice-tracks/static-order.md) | Range minimum | Count occurrences | Kth smallest |
| [Connectivity](practice-tracks/connectivity.md) | Component queries | Minimum spanning tree | Rollback across versions |
| [Shortest paths](practice-tracks/routes.md) | Unweighted route | Weighted route | Count and compare shortest routes |
| [Tree queries](practice-tracks/tree-queries.md) | Lowest common ancestor | Subtree sums | Path sums |
| [String search and indexing](practice-tracks/strings.md) | Pattern matches | Prefix match lengths | Count distinct substrings |
| [Network flow](practice-tracks/flow.md) | Maximum throughput | Costed flow with balances | Recover a minimum street cut |
| [Matching and vertex covers](practice-tracks/matching.md) | Bipartite matching | General matching | Cover coins with rows or columns |
| [Counting and convolution](practice-tracks/counting.md) | Binomial counts | Counts by summed price | Exact modular polynomial products |
| [Polynomial substitution](practice-tracks/polynomials.md) | Taylor shift | Compose formal series | Undo a substitution |
| [Integer geometry](practice-tracks/geometry.md) | Segment intersection | Point location | Closest pair |
| [Divisors and modular binomial coefficients](practice-tracks/number-theory.md) | Count divisors | Exact combinations | Modular combinations |
| [Dynamic programming state and transition order](practice-tracks/dp-state.md) | Unlimited coins | 0/1 knapsack | Subset path counts |
| [Sweep-line geometry](practice-tracks/sweep-line.md) | Orthogonal intersections | Static rectangle sums | Rectangle union |
| [Advanced DP optimizations](practice-tracks/optimized-dp.md) | Monotone partition splits | Knuth interval splits | Affine DP transitions |
| [Exploiting symmetry and repeated states](practice-tracks/state-and-symmetry.md) | Palindrome radii | Exact-length walks | All-root distance sums |

Each track starts with a prerequisite check. Worked solutions are collapsed so you can attempt the three problems first. Use the final transfer exercise to test whether you can recognize the technique in a different setting.
All six core tracks also include a problem from another judge. Open the statement and choose your approach before expanding the model solution and its checked adapter.

## Run a submission

From the checkout, replace `staticrmq` with the submission ID from any step.

```sh
python3 tools/catalog.py export /tmp/cp-practice staticrmq
c++ -std=c++17 -O2 /tmp/cp-practice/staticrmq.cpp -o /tmp/cp-practice/solution
/tmp/cp-practice/solution < tests/fixtures/staticrmq.in
```

Compare the result with `tests/fixtures/staticrmq.out`. The ZIP has the same ready-to-submit C++17 files under `submissions/` and includes the fixtures. CI compiles every standalone file and runs its fixtures. The catalog marks which problems also run against pinned Library Checker generators and checkers.

If you need to look up an API while working through a track, use the [header guide](headers.md). The [practice guide](practice.md) covers individual algorithms and how to reproduce the upstream checks.

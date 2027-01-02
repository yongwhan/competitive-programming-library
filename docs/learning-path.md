# Learning paths and self-checks

Try the prompt before opening the corresponding track. Use the check to diagnose your model, then choose an implementation and run the linked submission. Use the [contest CLI](contest.md) to compile and check fixtures.

## Choose a starting level

These levels describe prerequisites within this library. Suggested session lengths are practice budgets. Start with the first level whose exit check you cannot yet complete without opening a worked solution.

| Level | What to know first | Track sequence | Exit check |
| --- | --- | --- | --- |
| Foundations | Arrays, sorting, and a C++17 compile-run loop | [Prefix sums and two pointers](practice-tracks/prefix-sums.md), then [interval scheduling](practice-tracks/scheduling.md) | In 45 minutes, solve [Subarray Divisibility](verification.md#cses-subarray-divisibility) and explain how negative values affect prefix residues. |
| Core contest algorithms | Foundations, queues, and basic graph traversal | [Range queries](practice-tracks/range-queries.md), [connectivity](practice-tracks/connectivity.md), [shortest paths](practice-tracks/routes.md), [strings](practice-tracks/strings.md), [DP transitions](practice-tracks/dp-state.md), and [integer geometry](practice-tracks/geometry.md) | In 60 minutes, choose and defend implementations for [Building Teams](verification.md#cses-building-teams) and [Static Range Minimum Queries](verification.md#cses-static-range-minimum). Run both adapters or check your own solutions. |
| Combining techniques | Core algorithms and a proof of the data structure's invariant | [Static range order](practice-tracks/static-order.md), [tree queries](practice-tracks/tree-queries.md), [directed components](practice-tracks/directed-components.md), [matching](practice-tracks/matching.md), [number theory](practice-tracks/number-theory.md), and [counting and convolution](practice-tracks/counting.md) | In 75 minutes, solve [Planets Cycles](verification.md#cses-planets-cycles) and either [Coin Grid](verification.md#cses-coin-grid) or [Path Queries II](verification.md#cses-path-queries-ii). |
| Advanced reductions | Composition, asymptotic budgets, and independent checks for complex outputs | [Network flow](practice-tracks/flow.md), [sweep lines](practice-tracks/sweep-line.md), [advanced DP](practice-tracks/optimized-dp.md), [state and symmetry](practice-tracks/state-and-symmetry.md), and [polynomial substitution](practice-tracks/polynomials.md) | In 90 minutes, plan [Rectangle Union](verification.md#area-of-union-of-rectangles) and [Subarray Squares](verification.md#cses-subarray-squares). Implement one and test the boundary case that would break your model. |

### Run a checkpoint

Try the statement first. Write down the model, complexity, and one edge case before coding. If you can explain all three after solving, move on. If you get a working answer by trial and error, replay a related track and retry the checkpoint on a later day.

From the repository root, run this worked checkpoint in a POSIX shell. It checks the bundled Subarray Divisibility solution against the local oracle.

```sh
scratch=$(mktemp -d "${TMPDIR:-/tmp}/cp-checkpoint.XXXXXXXX")
workspace="$scratch/subarray-divisibility"
python3 tools/contest.py init cses_subarray_divisibility "$workspace" --with-solution
python3 tools/contest.py check cses_subarray_divisibility --source "$workspace/main.cpp" --oracle
```

To solve the exercise yourself, omit `--with-solution` and implement your answer in `"$workspace/main.cpp"` before running the check. Some CSES tasks accept many valid outputs.

Complete one round with the [printed reference drills](paper-practice.md) before using the booklet in a mock contest. Record how long lookup and transcription took separately.

## Choose by topic

| Path | Prerequisites | Sequence |
| --- | --- | --- |
| Arrays and order statistics | Prefix sums and binary search | [Range queries](practice-tracks/range-queries.md), then [static range order and frequency](practice-tracks/static-order.md) |
| Graph modeling | Graph traversal and basic sorting | [Connectivity](practice-tracks/connectivity.md), [shortest paths](practice-tracks/routes.md), [functional graphs](reference/graphs/functional_graph.md), then [tree queries](practice-tracks/tree-queries.md) or [network flow](practice-tracks/flow.md), then [matching and vertex covers](practice-tracks/matching.md) |
| String processing | Index ranges and linear scans | [String search and indexing](practice-tracks/strings.md), [palindrome radii](reference/strings/palindrome_radii.md), then [distinct palindromes](reference/strings/palindromic_tree.md) |
| Geometric queries | Sorting and integer arithmetic | [Integer geometry](practice-tracks/geometry.md), then [sweep lines](practice-tracks/sweep-line.md) or [rotating calipers](reference/geometry/furthest_pair.md) |
| Dynamic programming | State and transition design | [Basic DP transitions](practice-tracks/dp-state.md), [advanced DP](practice-tracks/optimized-dp.md), then [matrix powers](reference/mathematics/modular_matrix.md) or [rerooting](reference/trees/rerooting.md) |
| Counting | Modular arithmetic and polynomial coefficients | [Divisor queries](practice-tracks/number-theory.md), [counting and convolution](practice-tracks/counting.md), then [formal power series](reference/numerical-algorithms/formal_power_series.md) and [polynomial substitution](practice-tracks/polynomials.md) |

## Diagnostic exercises

### Read the constraints before picking a structure

There are 200,000 input values and 200,000 questions asking for the third smallest value in a subarray. Duplicates count. Which operations do you need, and what breaks if you store only a minimum in each interval?

<details>
<summary>Check your reasoning</summary>

A minimum cannot tell you how many values lie below a candidate rank. The static wavelet matrix stores interval membership by compressed key bits and returns an order statistic in logarithmic time. On `[2, 2, 5, 9]`, the third smallest is 5. Check that you convert a one-based rank to the API’s zero-based rank. [Static range track](practice-tracks/static-order.md)

</details>

### Model zero-cost movement

A grid permits free walking and paid warps with cost one. Every walk and warp counts as one graph edge. Which distance should the queue preserve?

<details>
<summary>Check your reasoning</summary>

The objective is the number of warps, even when a route takes many walking edges. Ordinary BFS minimizes the number of edges. Push free moves to the deque’s front and paid moves to its back so pending candidates are ordered by warp cost. [0–1 BFS](reference/graphs/zero_one_bfs.md)

</details>

### Check a sweep’s tie order

Two unit rectangles share a vertical edge. Predict the union area and perimeter, then decide whether exits or entries should run first at the shared x.

<details>
<summary>Check your reasoning</summary>

The area is 2 and the perimeter is 6. Visit entries first so the overlapping y interval stays covered while an ending rectangle hands off to a starting one. Counting the length of each toggle in arbitrary order could count the shared interior edge twice. [Sweep-line track](practice-tracks/sweep-line.md)

</details>

### Try to break a DP optimization

Take the squared interval-sum cost from Subarray Squares. What changes if input values can be negative? Try the three values `[2,-2,-2]` and test the Monge inequality at endpoints `0,1,2,3`.

<details>
<summary>Check your reasoning</summary>

The left side is `0² + (-4)² = 16`, and its right side is `(-2)² + (-2)² = 8`. The sufficient inequality fails. Verify split monotonicity separately before applying the optimization, or keep the full transition. [Advanced DP track](practice-tracks/optimized-dp.md)

</details>

### Compare all-root tree answers

For a path with four vertices, find the sum of distances from every vertex. What must a subtree message record so one edge traversal can update all of its distances together?

<details>
<summary>Check your reasoning</summary>

The sums are `[6,4,4,6]`. Store the subtree’s vertex count and its distance sum. Moving the reference point across an edge increments the sum by that count. Prefix and suffix merges allow you to exclude exactly the neighbor you are sending to. [Rerooting guide](reference/trees/rerooting.md)

</details>

### Count distinct palindromes online

Append the last `a` to `abab`. Which palindromic suffixes end at that character? Which is new, and why can at most one be new?

<details>
<summary>Check your reasoning</summary>

The new suffixes are `a`, `aba`, and `ababa`. Only `ababa` is new. Each shorter palindromic suffix is also a prefix of the longest one and therefore occurred before the final character arrived. [Palindromic tree](reference/strings/palindromic_tree.md) · [Timed practice problem](verification.md#timus-palindromes)

</details>

### Choose the diameter endpoints

Take the four corners of an axis-aligned rectangle, then add its center and any number of duplicates. Where can a maximum-distance pair occur? What happens to the opposite support line when it covers an entire edge?

<details>
<summary>Check your reasoning</summary>

The two diagonals tie for the diameter. Interior points and duplicates leave the hull unchanged. When the opposite support reaches a parallel edge, either endpoint is a candidate, so compare both. [Rotating calipers](reference/geometry/furthest_pair.md) · [Judge adapter](verification.md#furthest-pair)

</details>

### Turn a counting recurrence into a reciprocal

Start with `a[0] = 1` and `a[n] = a[n-1] + a[n-2]` for `n > 0`, taking terms at negative indices as zero. Which polynomial multiplied by the generating series cancels every positive-degree coefficient?

<details>
<summary>Check your reasoning</summary>

Use `1 - x - x²`. Its degree-`n` coefficient in the product is `a[n] - a[n-1] - a[n-2]` and the degree-zero term stays one. A reciprocal produces `1, 1, 2, 3, 5, …` modulo the chosen field prime. For this recurrence alone, a linear loop suffices. An inverse also handles recurrences with many nonzero coefficients. [Formal power series inverse](reference/numerical-algorithms/formal_power_series.md) · [Judge adapter](verification.md#inv-of-formal-power-series)

</details>

## Transfer exercises

After the worked examples, try the unworked problem at the end of [range queries](practice-tracks/range-queries.md#transfer-exercise), [tree queries](practice-tracks/tree-queries.md#transfer-exercise), or [strings](practice-tracks/strings.md#transfer-exercise). Score one point each for the algorithm choice, constraint analysis, and correctness argument before checking the suggested reasoning.

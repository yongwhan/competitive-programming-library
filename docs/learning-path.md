# Learning paths and self-checks

Try the prompt before opening the corresponding track. Use the check to diagnose your model, then choose an implementation and run the linked submission. Use the [contest CLI](contest.md) to compile and check fixtures.

| Path | Prerequisites | Sequence |
| --- | --- | --- |
| Arrays and order statistics | Prefix sums and binary search | [Range queries](practice-tracks/range-queries.md), then [static range order and frequency](practice-tracks/static-order.md) |
| Graph modeling | Graph traversal and basic sorting | [Connectivity](practice-tracks/connectivity.md), [shortest paths](practice-tracks/routes.md), then [tree queries](practice-tracks/tree-queries.md) or [network flow](practice-tracks/flow.md) |
| String processing | Index ranges and linear scans | [String search and indexing](practice-tracks/strings.md), then [palindromes](reference/strings/palindrome_radii.md) |
| Geometric queries | Sorting and integer arithmetic | [Integer geometry](practice-tracks/geometry.md), then [sweep lines](practice-tracks/sweep-line.md) |
| Dynamic programming | State and transition design | [Basic DP transitions](practice-tracks/dp-state.md), [advanced DP](practice-tracks/optimized-dp.md), then [matrix powers](reference/mathematics/modular_matrix.md) or [rerooting](reference/trees/rerooting.md) |
| Counting | Modular arithmetic and polynomial coefficients | [Divisor queries](practice-tracks/number-theory.md), then [counting and convolution](practice-tracks/counting.md) |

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

## Transfer exercises

After the worked examples, try the unworked problem at the end of [range queries](practice-tracks/range-queries.md#transfer-exercise), [tree queries](practice-tracks/tree-queries.md#transfer-exercise), or [strings](practice-tracks/strings.md#transfer-exercise). Score one point each for the algorithm choice, constraint analysis, and correctness argument before checking the suggested reasoning.

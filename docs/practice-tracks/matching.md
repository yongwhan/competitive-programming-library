# Matching and vertex covers

Decide whether to select disjoint edges, cover edges with vertices, or optimize a cost. First check whether the graph has two disjoint sides.

**Prerequisite check.** The left vertices A and B can use jobs {1, 2} and {1}, respectively. If A already has job 1, draw the alternating path that increases the matching size.

## 1. Apply — Matching on Bipartite Graph

**Submission** [`bipartitematching`](../verification.md#bipartitematching)

<details>
<summary>Worked solution</summary>

Use [Hopcroft–Karp](../reference/graphs/hopcroft_karp.md) with separate zero-based indices for people and jobs. Starting from B, walk to job 1, follow its matched edge back to A, and then walk to job 2. Flip the path to assign B to 1 and A to 2. The library batches shortest augmentations in `O((V + E) sqrt(V))` time. Skip each left vertex whose partner equals the right partition size when printing the pairs.

</details>

## 2. Choose — Matching on General Graph

**Submission** [`general_matching`](../verification.md#general-matching)

<details>
<summary>Worked solution</summary>

Use [blossom matching](../reference/graphs/blossom_matching.md) when edges join vertices in a single set and odd cycles are possible. A triangle has a maximum matching of size 1. Add an edge from one triangle vertex to a fourth vertex and the optimum can rise to 2. Contracting an odd alternating cycle lets the augmenting search continue past the cycle and recover the correct original edges. Add each undirected edge in both directions and print an edge once, from the smaller endpoint.

</details>

## 3. Combine — Coin Grid

**Submission** [`cses_coin_grid`](../verification.md#cses-coin-grid)

<details>
<summary>Worked solution</summary>

Create one vertex per row and column, with an edge per coin. Find a [minimum bipartite vertex cover](../reference/graphs/hopcroft_karp.md) or call [the grid wrapper](../reference/graphs/grid_assignment.md). For coins at `(0,0)` and `(1,0)`, the matching has size 1. From the unmatched row, reach column 0 and then the matched row. The cover keeps the reached column and no rows. The matching size certifies that one line is optimal. Convert each selected index to the judge's one-based numbering.

</details>

### Transfer exercise

**Attempt.** Every worker must receive a distinct job. Any pairing is allowed, and each worker–job pair has an individual cost. How do you minimize total cost? What if some pairings are forbidden?

<details>
<summary>Model solution</summary>

For a complete cost matrix, use [Hungarian assignment](../reference/graphs/hungarian_assignment.md) with workers as rows and jobs as columns. Require at least as many columns as rows. With forbidden pairings, give only allowed worker-to-job edges to a [min-cost flow network](../reference/graphs/min_cost_max_flow.md) with unit capacities. Demand flow equal to the number of workers and report infeasible if that amount cannot be sent.

</details>

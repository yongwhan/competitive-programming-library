# Shortest paths

Recover an unweighted route, generalize it to nonnegative costs, and then compute statistics over all shortest routes.

**Prerequisite check.** Give an example where the path with the fewest edges has a larger total cost.

## 1. Apply — Message Route

**Submission** [`message_route`](../verification.md#message-route)

<details>
<summary>Worked solution</summary>

Use [BFS distances](../reference/graphs/unweighted_graph.md), then walk from the target to a neighbor one layer closer to the source. Reverse the resulting vertex list. In a graph with routes `1–2–5` and `1–3–4–5`, vertex 5 is in layer 2, and backtracking through 2 yields the three vertices `1 2 5`. Each step removes exactly one edge from a shortest route, so the backtrack reaches the source in the minimum number of edges.

Time and space are `O(n + m)`. Print `IMPOSSIBLE` if the target lacks a distance. Report the number of vertices in the route.

</details>

## 2. Choose — Shortest Path

**Submission** [`shortest_path`](../verification.md#shortest-path)

<details>
<summary>Worked solution</summary>

Use [Dijkstra](../reference/graphs/shortest_paths.md) when edges have different nonnegative costs. With costs 2 on `s→a`, 3 on `a→t`, and 9 on `s→t`, the two-edge route costs 5. Call `shortest_paths_with_predecessors` and use `result.path_to(target)`. The witness must begin at the source, end at the target, use only existing directed edges, and have the reported total cost. Compare the cost with an independently computed optimum when testing. Parallel edges can have different weights, so check that a real edge realizes each distance difference.

Dijkstra takes `O(n + m log(m + 1))` time with stale heap entries. Recovery takes time proportional to the path length. Output `-1` for an unreachable target.

</details>

## 3. Combine — Investigation

**Submission** [`investigation`](../verification.md#investigation)

<details>
<summary>Worked solution</summary>

After Dijkstra, process reachable vertices by increasing distance. The strictly positive flight costs make each tight edge go forward in this order. Along a tight edge add the predecessor’s route count and update the minimum and maximum number of flights with its corresponding value plus one. For `1→5` of cost 4, `1→2→5` of costs 1 and 3, and `1→2→3→5` of costs 1, 1, and 2, the answer is `4 3 1 3`. Every shortest route has one last tight edge, so the transitions count all such routes and preserve both extrema.

Sorting costs `O(n log n)` and the extra scan costs `O(m)`. Count parallel flights separately and reduce only the route count modulo 1,000,000,007. A zero count modulo that number says nothing about reachability.

</details>

### Choose by the cost model

| What changes in the same routing problem | Algorithm |
| --- | --- |
| Every move counts once | [BFS](../reference/graphs/unweighted_graph.md) |
| Moves cost either zero or one | [0–1 BFS](../reference/graphs/zero_one_bfs.md) |
| Moves have arbitrary nonnegative costs | [Dijkstra](../reference/graphs/shortest_paths.md) |
| Many queries name different endpoints in a graph of a few hundred vertices | [Floyd–Warshall](../reference/graphs/floyd_warshall.md) |
| Moves follow a DAG and prices may be negative | [Weighted DAG relaxation](../reference/graphs/dag_shortest_paths.md) |

With routes `s→t` of cost 1 and `s→a→t` of cost 0 on both edges, BFS chooses the direct route and 0–1 BFS chooses the free one. If the edges instead cost 9, 2, and 3, Dijkstra chooses `s→a→t` at cost 5. In a DAG with costs 1, 3, and −5, process all incoming edges before visiting `t` to get −2.

For [Shortest Routes II](../verification.md#cses-shortest-routes-ii), spend cubic time once and answer each query with one lookup. Insert both directions of each road. If there are only a few distinct sources and the graph is large and sparse, group queries by source and run Dijkstra only from those vertices.

### Transfer exercise

**Attempt.** A grid allows free moves along arrows and paid moves in other directions. Find the fewest paid moves from the top-left cell to the bottom-right cell.

<details>
<summary>Model solution</summary>

Use 0–1 BFS and generate neighbors on demand. Push free moves to the front and paid moves to the back. Validate the returned route by simulating each legal move and counting the paid ones. Then try [Monsters](../verification.md#cses-monsters). Here movement takes one turn, and the extra constraint is a strict arrival deadline. Compute the earliest monster time for every cell with multi-source BFS, then reject any player step arriving at or after that time. Play back each move in a candidate witness and check the boundary, walls, and deadline at every step.

</details>

### Transfer to another judge

**Attempt.** Work out which moves consume the resource the judge minimizes. Include a route with many free moves in your tests. [Wizard in Maze](https://atcoder.jp/contests/abc176/tasks/abc176_d?lang=en)

<details>
<summary>Model solution and verification</summary>

Orthogonal steps have cost zero and allowed warps cost one. Generate neighbors on demand and place zero-cost relaxations at the front of the deque. Leaving both kinds of step at the back would optimize the number of moves. [Checked adapter](../verification.md#atcoder-wizard-in-maze)

</details>

### Advanced transfer

**Attempt.** Decide whether reaching a vertex with one switch setting lets you skip a second visit with the other setting. [Crystal Switches](https://atcoder.jp/contests/abc277/tasks/abc277_e)

<details>
<summary>Model solution and verification</summary>

Track the vertex and the parity of all toggles so far. A switch connects the two copies of its vertex at zero cost. Traversing an open road stays in the current layer and costs one. Every physical action corresponds to one edge in this graph, so the better distance to the two target states minimizes road traversals. The two-layer 0–1 BFS takes linear time and space. [Checked adapter](../verification.md#atcoder-crystal-switches)

</details>

### Advanced transfer

**Attempt.** Draw a graph with a negative cycle reachable from the source and a target whose best distance is still finite. [Single source shortest path, negative weights](https://open.kattis.com/problems/shortestpath3)

<details>
<summary>Model solution and verification</summary>

Run Bellman–Ford from the specified source. A relaxation still possible after the usual passes identifies a vertex affected by a reachable negative cycle. Anything reachable from such an improvement has arbitrarily low path costs. Test a reachable cycle with a downstream query, a branch the cycle cannot reach, and an unreachable cycle. Return each result as a finite distance, `-Infinity`, or `Impossible`. [Checked adapter](../verification.md#kattis-shortestpath3)

</details>

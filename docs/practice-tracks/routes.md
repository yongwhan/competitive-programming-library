# Shortest paths

Recover an unweighted route, generalize it to nonnegative costs, and then compute statistics over all shortest routes.

**Prerequisite check.** Give an example where the path with the fewest edges has a larger total cost.

## 1. Apply — Message Route

**Submission** [`message_route`](../verification.md#message-route)

**Worked solution.** Use [BFS distances](../reference/graphs/unweighted_graph.md), then walk from the target to a neighbor one layer closer to the source. Reverse the resulting vertex list. In a graph with routes `1–2–5` and `1–3–4–5`, vertex 5 is in layer 2, and backtracking through 2 yields the three vertices `1 2 5`. Each step removes exactly one edge from a shortest route, so the backtrack reaches the source in the minimum number of edges.

Time and space are `O(n + m)`. Print `IMPOSSIBLE` if the target lacks a distance. Report the number of vertices in the route.

## 2. Choose — Shortest Path

**Submission** [`shortest_path`](../verification.md#shortest-path)

**Worked solution.** Use [Dijkstra](../reference/graphs/shortest_paths.md) when edges have different nonnegative costs. With costs 2 on `s→a`, 3 on `a→t`, and 9 on `s→t`, the two-edge route costs 5. Recover one route by searching from `s` using only tight edges, where `dist[u] + w = dist[v]`. Every shortest route uses tight edges. Conversely, along a tight path the edge costs telescope to the distance of the destination.

The search adds `O(n + m)` to Dijkstra’s `O(n + m log(m + 1))` bound for a heap with stale entries. Mark first visits during recovery because zero-weight edges can form tight cycles. Output `-1` for an unreachable target.

## 3. Combine — Investigation

**Submission** [`investigation`](../verification.md#investigation)

**Worked solution.** After Dijkstra, process reachable vertices by increasing distance. The strictly positive flight costs make each tight edge go forward in this order. Along a tight edge add the predecessor’s route count and update the minimum and maximum number of flights with its corresponding value plus one. For `1→5` of cost 4, `1→2→5` of costs 1 and 3, and `1→2→3→5` of costs 1, 1, and 2, the answer is `4 3 1 3`. Every shortest route has one last tight edge, so the transitions count all such routes and preserve both extrema.

Sorting costs `O(n log n)` and the extra scan costs `O(m)`. Count parallel flights separately and reduce only the route count modulo 1,000,000,007. A zero count modulo that number says nothing about reachability.

### Transfer exercise

**Attempt.** A grid allows free moves along arrows and paid moves in other directions. Find the fewest paid moves from the top-left cell to the bottom-right cell.

<details>
<summary>Model solution</summary>

Use 0–1 BFS and generate neighbors on demand. Push free moves to the front and paid moves to the back. Ordinary BFS counts steps; a chain of free moves can be longer than an expensive shortcut.

</details>

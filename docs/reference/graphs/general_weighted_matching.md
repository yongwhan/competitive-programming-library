# General weighted matching

[Header source](../../../include/graphs/general_weighted_matching.hpp) · [All reference guides](../../headers.md)

Find a maximum-total-weight matching in an undirected graph, including graphs with odd cycles. The solver uses Edmonds' weighted blossom algorithm in `O(V³)` time and `O(V²)` space.

## API

- Construct `cp::GeneralWeightedMatching matching(n)` for `n >= 0` vertices numbered from 0 through `n - 1`.
- Call `matching.add_edge(u, v, weight)` with in-range endpoints and a signed 64-bit integer weight. Parallel edges contribute only their largest positive weight. Loops and nonpositive edges are ignored.
- `auto [weight, partner] = matching.solve()` returns the optimum weight and a symmetric partner vector, with `-1` for unmatched vertices. You may add edges and call `solve()` again. Each solve starts a fresh search.

## Correctness sketch

The algorithm starts with feasible vertex duals and an empty matching. It searches for augmenting paths on tight edges, contracting odd alternating cycles into blossoms. Each contracted blossom has a base, and the parity of the route from that base determines how to lift a matched edge when the matching is updated. When the search stalls, a dual adjustment either tightens another edge, lets a zero-dual blossom expand, or reaches a zero dual at a free vertex. The final matching uses tight edges, saturates the odd-set constraints of positive-dual blossoms, and leaves only zero-dual vertices unmatched. These complementary slackness conditions certify maximum total weight.

## Runnable example

The three vertices of the triangle can be matched to each other, or one can match outside it. The optimum takes edges `0–3` and `1–2`.

```cpp
#include <iostream>

#include "graphs/general_weighted_matching.hpp"

int main() {
    cp::GeneralWeightedMatching matching(4);
    matching.add_edge(0, 1, 9);
    matching.add_edge(0, 2, 9);
    matching.add_edge(1, 2, 9);
    matching.add_edge(0, 3, 8);

    const auto [weight, partner] = matching.solve();
    std::cout << weight << '\n';
    for (int u = 0; u < 4; ++u)
        if (u < partner[u]) std::cout << u << ' ' << partner[u] << '\n';
}
```

```text
17
0 3
1 2
```

## Contest edge cases

- The objective is weight, with any matching cardinality allowed. The empty graph and graphs with only nonpositive edges return weight zero. Tied optima may return different valid partners.
- Four times the largest supplied positive weight must fit in `std::int64_t`. Keep vertex counts within the limits of quadratic storage and cubic running time.
- An optimum of exactly `INT64_MAX` is valid. If the optimum exceeds that value, `solve()` throws `std::overflow_error`.
- For complete bipartite minimum-cost assignment where each row must receive a column, use [Hungarian assignment](hungarian_assignment.md).
- [Library Checker adapter](../../../examples/library-checker/general_weighted_matching.cpp)

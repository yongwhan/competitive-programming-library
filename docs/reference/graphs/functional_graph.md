# Functional graph

[Header source](../../../include/graphs/functional_graph.hpp) · [All reference guides](../../headers.md)

Use this structure when every vertex has exactly one outgoing edge, such as a teleporter or successor function.

## API

- Construct `cp::FunctionalGraph(successor)` from a vector of zero-based successors. For maximum tail depth `D`, preprocessing time and space are `O(n (1 + log(D+1)))`.
- `jump(v, steps)` returns the vertex reached after exactly `steps` edges. It accepts a full `std::uint64_t` step count. A jump that reaches a cycle takes constant time, and a jump that ends in a tail takes `O(log(steps+1))`.
- `distance(from, to)` returns the first visit time to `to`, or `-1` if unreachable. It takes `O(log(D+1))` for a reachable tail candidate and constant time for a cycle target.
- `orbit_size(v)` returns the number of distinct vertices visited before the first repeat in constant time.
- `tail_steps_while(v, accept)` counts successor steps on the tail up to and including its cycle entry. The accepted vertices must be a prefix of that walk. If the start fails the predicate or already belongs to a cycle, the result is zero. Uses logarithmically many jumps in the tail length.

## Correctness sketch

Peel vertices with indegree zero. The remaining vertices form disjoint directed cycles. Walk each cycle to record its positions, then traverse the peeled vertices in reverse order to propagate a cycle entry and tail depth from each successor. A jump that reaches a cycle wraps by the cycle length. Smaller jumps use powers of two stored only up to the maximum tail depth. A target in a tail must appear at the difference in depths. A cycle target in the same component is reached after the starting tail and the forward cyclic offset.

## Runnable example

```cpp
#include <iostream>

#include "graphs/functional_graph.hpp"

int main() {
    const cp::FunctionalGraph graph({1, 2, 1, 3});
    std::cout << graph.jump(0, 5) << ' ' << graph.distance(0, 2) << '\n';
    std::cout << graph.distance(1, 0) << ' ' << graph.orbit_size(0) << '\n';
}
```

```text
1 2
-1 3
```

## Contest edge cases

- A self-loop is a cycle of length one. A vertex reaches itself in zero steps.
- Two tails can lead to the same cycle without reaching each other.
- Empty graphs can be constructed. Invalid successors and query vertices throw `std::out_of_range`. Convert one-based input at the adapter boundary.
- For practice, use [Planets Queries I](../../verification.md#cses-planets-queries-i), [Planets Queries II](../../verification.md#cses-planets-queries-ii), and [Planets Cycles](../../verification.md#cses-planets-cycles).

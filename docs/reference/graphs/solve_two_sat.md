# Batch 2-SAT

[Header source](../../../include/graphs/solve_two_sat.hpp) · [All reference guides](../../headers.md)

## API

`cp::solve_two_sat(n, clauses)` takes pairs of literal IDs. For variable `v`, encode the positive literal as `2*v` and its negation as `2*v+1`. It returns an optional assignment in variable order in O(n + number of clauses) time and space.

## Correctness sketch

For every clause `(a OR b)`, insert the implications `NOT a -> b` and `NOT b -> a`. A variable and its negation cannot share a strongly connected component. Otherwise, setting the member in the later topological component to true satisfies every implication.

## Runnable example

```cpp
#include <iostream>
#include "graphs/solve_two_sat.hpp"

int main() {
    const auto answer = cp::solve_two_sat(2, {{0, 0}, {3, 3}});
    std::cout << (*answer)[0] << ' ' << (*answer)[1] << '\n';
}
```

```text
1 0
```

## Contest edge cases

- Duplicate the literal in a clause that forces one value.
- An assignment containing no variables is valid for an empty formula.
- An unsatisfiable formula returns an empty optional.

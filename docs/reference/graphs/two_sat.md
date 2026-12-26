# 2-SAT

[Header source](../../../include/graphs/two_sat.hpp) · [All reference guides](../../headers.md)

Use for Boolean constraints expressible as a conjunction of clauses with at most two literals each.

## API

- Construct `cp::TwoSat(variables)`. A `TwoSat::Literal{index, value}` is true when the variable equals `value`. The default value is true, and `!literal` flips it.
- `add_clause(a, b)` adds `a OR b`. `force(a)` adds a unit clause.
- `solve()` returns a satisfying assignment indexed by variable, or `std::nullopt` when the constraints conflict.

## Correctness sketch

Each disjunction adds the implications `!a -> b` and `!b -> a`. A variable and its negation in the same strongly connected component force each other, which makes the formula impossible. Otherwise, pick the literal in the later topological component for each variable. The pair of implications for any clause would contradict that component ordering if both literals were false.

## Runnable example

Forcing `a` true makes `b` true through the clause `!a OR b`. Forcing `b` false afterwards creates a contradiction.

```cpp
#include <iostream>

#include "graphs/two_sat.hpp"

int main() {
    cp::TwoSat formula(2);
    const cp::TwoSat::Literal a{0}, b{1};
    formula.add_clause(!a, b);
    formula.force(a);
    const auto assignment = formula.solve();
    if (!assignment) return 1;
    std::cout << (*assignment)[0] << ' ' << (*assignment)[1] << '\n';
    formula.force(!b);
    std::cout << formula.solve().has_value() << '\n';
}
```

```text
1 1
0
```

## Contest edge cases

- Convert signed one-based judge literals at the input boundary. Here the variable is zero-based and polarity is separate.
- `a OR !a` is a tautology. Forcing both a literal and its negation is contradictory.
- A formula can have multiple valid assignments. Check the clauses, rather than a preferred assignment.

# Deque with ordered aggregation

[Header source](../../../include/data-structures/aggregate_deque.hpp) · [All reference guides](../../headers.md)

Maintain the fold of a sequence as values enter or leave either end.

## API

- `cp::AggregateDeque(identity, combine)` starts empty. Supply copyable values and an associative operation with the given identity.
- `push_front` and `push_back` insert values. `pop_front` and `pop_back` require a nonempty deque.
- `fold()` returns the front-to-back fold or the identity. `size()` and `empty()` report the sequence size.

With constant-size values and constant-time combination, pushes and pops are amortized O(1), the fold is O(1), and storage is O(n) in the maximum live size.

## Correctness sketch

The front stack stores elements in reverse stack order and combines each new value before the existing aggregate. The back stack combines in insertion order. If a pop finds its stack empty, split the opposite stack near its halfway point and rebuild both aggregates. Their size difference drops from n to at most one before the pop. With a sufficiently large constant times that difference as potential, the drop pays for rebuilding. Joining the two aggregates preserves sequence order.

## Runnable example

```cpp
#include <iostream>
#include <string>

#include "data-structures/aggregate_deque.hpp"

int main() {
    cp::AggregateDeque window(std::string{}, [](const std::string& a, const std::string& b) {
        return a + b;
    });
    window.push_back("b");
    window.push_front("a");
    window.push_back("c");
    window.pop_front();
    std::cout << window.fold() << '\n';
}
```

```text
bc
```

## Contest edge cases

- A pop that triggers a rebuild can take linear time.
- Function composition must apply earlier functions first.
- Use an [aggregate queue](aggregate_queue.md) if all deletions happen at the front.

# Queue with ordered aggregation

[Header source](../../../include/data-structures/aggregate_queue.hpp) · [All reference guides](../../headers.md)

Use when values enter at the back, leave from the front, and each query folds the entire current window. Examples include sliding minimum, GCD, and function composition.

## API

- `cp::AggregateQueue(identity, combine)` starts empty. Supply a copyable value type and an associative `combine(left, right)` with the given identity.
- `push(value)` appends at the back. `pop()` removes the front and requires a nonempty queue.
- `fold()` combines values in front-to-back order and returns the identity when empty. `size()` and `empty()` report the current size.

With constant-size values and a constant-time combine, push and pop are amortized O(1), fold is O(1), and storage is proportional to the largest queue size so far. A pop can take linear time when it transfers the back stack.

## Correctness sketch

The back stack keeps aggregates in insertion order. When the front stack empties, moving elements from the back stack reverses their stack order. Each newly moved element goes before the existing front aggregate. The fold joins the front aggregate and then the back aggregate, which is queue order. Each element moves at most once.

## Runnable example

Concatenation makes the order visible. The first pop transfers the back stack, then the next push leaves elements on both stacks.

```cpp
#include <iostream>
#include <string>

#include "data-structures/aggregate_queue.hpp"

int main() {
    const auto concatenate = [](const std::string& left, const std::string& right) {
        return left + right;
    };
    cp::AggregateQueue window(std::string{}, concatenate);
    window.push("a");
    window.push("b");
    window.pop();
    window.push("c");
    std::cout << window.fold() << '\n';
    window.pop();
    std::cout << window.fold() << '\n';
}
```

```text
bc
c
```

## Contest edge cases

- Function composition is associative and order-sensitive. When functions are applied in insertion order, `combine(f, g)` means apply `f` first, then `g`.
- Track the identity explicitly. For minimum queries it can be a value above every possible input. For affine composition it is the function `x → x`.
- Arbitrary deletions and middle edits need a structure such as an [implicit treap](implicit_treap.md).

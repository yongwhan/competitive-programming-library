# Lazy action

[Header source](../../../include/data-structures/lazy_action.hpp) · [All reference guides](../../headers.md)

Define a uniform pointwise update for the [implicit treap](implicit_treap.md) or [link-cut tree](../trees/link_cut_tree.md).

## API

- `cp::make_lazy_action<Tag>(map, compose)` packages the two callbacks for use when constructing a tree.
- `map(tag, fold, length)` returns the updated ordered fold of the segment. The tree also maps individual values with length 1.
- `compose(newer, older)` returns a tag equivalent to applying `older` first and then `newer`. Tags must be copyable and need no default constructor or identity value.

## Correctness sketch

For two consecutive segments with folds `x` and `y` and lengths `m` and `n`, mapping the combined fold with length `m + n` must equal combining the separate mapped folds with lengths `m` and `n`. This lets the tree update its cached fold immediately and postpone mapping its children. Composing successive tags preserves the effect of every postponed update. Applying the same pointwise update at every position also commutes with reversing the segment.

## Runnable example

Compose multiplication by 2 followed by addition of 3. The original two elements have sum 5. Their updated sum is `2 × 5 + 3 × 2 = 16`.

```cpp
#include <iostream>

#include "data-structures/lazy_action.hpp"

struct Affine {
    int multiplier;
    int offset;
};

int main() {
    const auto update = cp::make_lazy_action<Affine>(
        [](Affine tag, int sum, std::size_t length) {
            return tag.multiplier * sum + tag.offset * static_cast<int>(length);
        },
        [](Affine newer, Affine older) {
            return Affine{newer.multiplier * older.multiplier,
                          newer.multiplier * older.offset + newer.offset};
        });

    const auto combined = update.compose({1, 3}, {2, 0});
    std::cout << update.map(combined, 5, 2) << '\n';
}
```

```text
16
```

## Contest edge cases

- Affine assignment is multiplication by zero followed by an offset. It is a useful check that composition uses the correct order.
- Updates dependent on an element’s position or distance from a path endpoint need a different policy. These callbacks receive only the fold and the segment length.
- Keep mapping, composition, and tag copying constant-time for the bounds in the tree guides. Choose arithmetic that can represent intermediate products and accumulated tags.

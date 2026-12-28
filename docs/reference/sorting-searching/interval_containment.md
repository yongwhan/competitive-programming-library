# Count closed interval containments

[Header source](../../../include/sorting-searching/interval_containment.hpp) · [All reference guides](../../headers.md)

For every input interval, count how many others it contains and how many contain it.

## API

`count_interval_containments(intervals)` accepts closed integer intervals with left endpoint at most right endpoint. Its two count vectors use the original input order.

## Correctness sketch

Sort left endpoints ascending and right endpoints descending. When examining an interval, later intervals can be contained by it exactly when their ends are at most its end. Earlier intervals contain it when their ends are at least its end. Fenwick prefix sums count both sets after compressing the ends. Process identical intervals as one group and add the other copies explicitly.

## Runnable example

```cpp
#include <iostream>

#include "sorting-searching/interval_containment.hpp"

int main() {
    const auto result = cp::count_interval_containments({{1, 5}, {1, 4}, {2, 5}});
    std::cout << result.contains[0] << ' ' << result.contained_by[1] << '\n';
}
```

```text
2 1
```

## Contest edge cases

Containment includes equal endpoints. Equal intervals count each other, and an interval never counts itself. The algorithm takes O(n log(n+1)) time and O(n) space. [CSES task](https://cses.fi/problemset/task/2169/)

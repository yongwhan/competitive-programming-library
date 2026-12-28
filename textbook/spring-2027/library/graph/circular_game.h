#pragma once
#include "retrograde.h"
#include <array>
#include <utility>

namespace cplib {
// Result[p*n+x] is from the perspective of player p to move.
// Each offset is in [1,n); position zero is terminal for both players.
inline std::vector<Outcome> circular_game(
    int n, const std::array<std::vector<int>, 2>& moves) {
    std::vector<int> remaining(2 * n);
    for (int p = 0; p < 2; ++p)
        for (int x = 1; x < n; ++x) remaining[p * n + x] = (int)moves[p].size();
    return retrograde(std::move(remaining), [&](int v, auto edge) {
        int prev = 1 - v / n, x = v % n;
        for (int d : moves[prev]) {
            int y = x - d;
            if (y < 0) y += n;
            if (y != 0) edge(prev * n + y);
        }
    });
}
}  // namespace cplib

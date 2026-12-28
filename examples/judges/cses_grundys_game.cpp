// SPDX-License-Identifier: MIT
#include <iostream>

#include "mathematics/impartial_games.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    if (!(std::cin >> t)) return 0;
    // A036685 gives the losing positions over the task's range (n <= 1e6).
    // The last reported zero is 1222, from computations extending beyond the
    // input bound. No general claim about larger heaps is needed here.
    constexpr int last_losing = 1222;
    const auto grundy = cp::unequal_split_grundy(last_losing);
    while (t--) {
        int n;
        std::cin >> n;
        std::cout << (n > last_losing || grundy[n] != 0 ? "first\n" : "second\n");
    }
}

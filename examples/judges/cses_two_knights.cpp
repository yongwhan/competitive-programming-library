// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>

#include "introductory/grid_constructions.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::int64_t n;
    if (!(std::cin >> n)) return 0;
    for (std::int64_t side = 1; side <= n; ++side) {
        std::cout << cp::nonattacking_knight_pairs(side) << '\n';
    }
}

// SPDX-License-Identifier: MIT
#include <iomanip>
#include <iostream>
#include <vector>

#include "mathematics/random_walk_occupancy.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int k;
    if (!(std::cin >> k)) return 0;
    constexpr int side = 8;
    constexpr int cells = side * side;
    std::vector<std::vector<int>> neighbors(cells);
    for (int i = 0; i < cells; ++i) {
        if (i / side > 0) neighbors[i].push_back(i - side);
        if (i / side < side - 1) neighbors[i].push_back(i + side);
        if (i % side > 0) neighbors[i].push_back(i - 1);
        if (i % side < side - 1) neighbors[i].push_back(i + 1);
    }
    const auto answer = cp::expected_empty_after_walks(neighbors, k);
    std::cout << std::fixed << std::setprecision(6) << answer << '\n';
}

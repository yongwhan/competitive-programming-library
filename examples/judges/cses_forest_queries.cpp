// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

#include "data-structures/grid_range_sum.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<std::vector<std::int64_t>> cells(n, std::vector<std::int64_t>(n));
    for (auto& row : cells) {
        std::string line;
        std::cin >> line;
        for (std::size_t x = 0; x < n; ++x) row[x] = line[x] == '*';
    }

    const cp::GridPrefixSum forest(cells);
    while (q--) {
        std::size_t top, left, bottom, right;
        std::cin >> top >> left >> bottom >> right;
        std::cout << forest.sum(top - 1, left - 1, bottom, right) << '\n';
    }
}

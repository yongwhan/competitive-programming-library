// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "graphs/hungarian_assignment.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::vector<std::int64_t>> costs(n, std::vector<std::int64_t>(n));
    for (auto& row : costs) {
        for (auto& value : row) std::cin >> value;
    }
    const auto assignment = cp::hungarian_assignment(costs);
    std::cout << assignment.cost << '\n';
    for (std::size_t row = 0; row < n; ++row) std::cout << row + 1 << ' ' << assignment.column_for_row[row] + 1 << '\n';
}

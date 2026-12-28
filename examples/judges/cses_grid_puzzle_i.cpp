// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "graphs/grid_assignment.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    std::cin >> n;
    std::vector<int> rows(n), columns(n);
    for (auto& value : rows) std::cin >> value;
    for (auto& value : columns) std::cin >> value;
    std::vector<std::vector<int>> weights(n, std::vector<int>(n));

    const auto result = cp::maximum_weight_grid_selection(rows, columns, weights);
    if (!result) {
        std::cout << "-1\n";
        return 0;
    }
    for (const auto& row : result->cells) std::cout << row << '\n';
}

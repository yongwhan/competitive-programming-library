// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "graphs/hungarian_assignment.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t size;
    if (!(std::cin >> size)) {
        return 0;
    }
    std::vector<std::vector<std::int64_t>> costs(size, std::vector<std::int64_t>(size));
    for (auto& row : costs) {
        for (auto& value : row) {
            std::cin >> value;
        }
    }

    const auto result = cp::hungarian_assignment(costs);
    std::cout << result.cost << '\n';
    for (std::size_t row = 0; row < size; ++row) {
        if (row != 0) {
            std::cout << ' ';
        }
        std::cout << result.column_for_row[row];
    }
    std::cout << '\n';
}

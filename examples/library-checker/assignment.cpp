// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "graphs/hungarian_assignment.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t size;
    if (!(std::cin >> size)) {
        return 0;
    }
    cp::IncrementalHungarianAssignment solver(size);
    for (std::size_t row = 0; row < size; ++row) {
        std::vector<std::int64_t> costs(size);
        for (auto& value : costs) {
            std::cin >> value;
        }
        solver.add_row(std::move(costs));
    }

    const auto& result = solver.result();
    std::cout << result.cost << '\n';
    for (std::size_t row = 0; row < size; ++row) {
        if (row != 0) {
            std::cout << ' ';
        }
        std::cout << result.column_for_row[row];
    }
    std::cout << '\n';
}

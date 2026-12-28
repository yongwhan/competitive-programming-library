// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>

#include "graphs/assignment_matching.hpp"
#include "graphs/hungarian_assignment.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t size;
    if (!(std::cin >> size)) {
        return 0;
    }
    cp::BasicIncrementalHungarianAssignment<long double> solver(size);
    for (std::size_t row = 0; row < size; ++row) {
        std::vector<long double> costs(size);
        for (auto& value : costs) {
            std::cin >> value;
        }
        solver.add_row(std::move(costs));
    }

    const auto& result = solver.result();
    // The pinned problem uses integral costs small enough to compute exactly in long double.
    const auto row_total = std::accumulate(result.row_potential.begin(), result.row_potential.end(), 0.0L);
    const auto optimum = std::accumulate(result.column_potential.begin(), result.column_potential.end(), row_total);
    std::cout << static_cast<std::int64_t>(optimum) << '\n';
    for (std::size_t row = 0; row < size; ++row) {
        if (row != 0) {
            std::cout << ' ';
        }
        std::cout << result.column_for_row[row];
    }
    std::cout << '\n';
}

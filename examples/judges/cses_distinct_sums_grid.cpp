// SPDX-License-Identifier: MIT
#include <iostream>
#include <cstddef>
#include <vector>

#include "introductory/grid_board_constructions.hpp"

namespace {

void print_row(const std::vector<int>& values) {
    for (std::size_t i = 0; i < values.size(); ++i) {
        std::cout << (i == 0 ? "" : " ") << values[i];
    }
    std::cout << '\n';
}

}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    if (const auto grid = cp::grid_with_distinct_line_sums(n)) {
        for (const auto& row : *grid) print_row(row);
    } else {
        std::cout << "IMPOSSIBLE\n";
    }
}

// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "graphs/grid_assignment.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    std::cin >> n >> m;
    std::vector<std::string> grid(n);
    for (auto& row : grid) std::cin >> row;
    const auto coloring = cp::recolor_three_letter_grid(grid);
    if (coloring) {
        for (const auto& row : *coloring) std::cout << row << '\n';
    } else {
        std::cout << "IMPOSSIBLE\n";
    }
}

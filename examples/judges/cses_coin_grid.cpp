// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "graphs/grid_assignment.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    std::cin >> n;
    std::vector<std::string> grid(n);
    for (auto& row : grid) std::cin >> row;
    const auto cover = cp::minimum_grid_line_cover(grid, 'o');
    std::cout << cover.rows.size() + cover.columns.size() << '\n';
    for (auto row : cover.rows) std::cout << "1 " << row + 1 << '\n';
    for (auto col : cover.columns) std::cout << "2 " << col + 1 << '\n';
}

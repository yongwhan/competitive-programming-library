// SPDX-License-Identifier: MIT
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "introductory/grid_constructions.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<std::string> grid(n);
    for (auto& row : grid) std::cin >> row;
    for (const auto& row : cp::recolor_four_color_grid(std::move(grid))) std::cout << row << '\n';
}

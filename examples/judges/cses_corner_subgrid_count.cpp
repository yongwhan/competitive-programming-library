// SPDX-License-Identifier: MIT
#include <iostream>
#include <string>
#include <vector>

#include "numerical-algorithms/packed_counts.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::string> grid(n);
    for (auto& row : grid) std::cin >> row;
    std::cout << cp::count_one_corner_rectangles(grid) << '\n';
}

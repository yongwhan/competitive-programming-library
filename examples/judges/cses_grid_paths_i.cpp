// SPDX-License-Identifier: MIT
#include <iostream>
#include <string>
#include <vector>

#include "dynamic-programming/grid_path_dp.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::string> grid(n);
    for (auto& row : grid) std::cin >> row;
    std::cout << cp::monotone_grid_path_count<1'000'000'007>(grid, '*') << '\n';
}

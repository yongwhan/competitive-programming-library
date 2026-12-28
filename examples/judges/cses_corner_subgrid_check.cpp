// SPDX-License-Identifier: MIT
#include <iostream>
#include <string>
#include <vector>

#include "numerical-algorithms/packed_counts.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    if (!(std::cin >> n >> k)) return 0;
    std::vector<std::string> grid(n);
    for (auto& row : grid) std::cin >> row;
    const auto found = cp::same_letter_corner_rectangles(grid);
    for (int c = 0; c < k; ++c) std::cout << (found[c] ? "YES\n" : "NO\n");
}

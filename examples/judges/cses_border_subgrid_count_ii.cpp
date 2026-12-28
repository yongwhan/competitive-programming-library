// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "dynamic-programming/letter_subgrid_counts.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    unsigned letters;
    std::cin >> n >> letters;
    std::vector<std::string> grid(n);
    for (auto& row : grid) std::cin >> row;

    const auto answer = cp::monochromatic_border_rectangles(grid);
    for (unsigned i = 0; i < letters; ++i) std::cout << answer[i] << '\n';
}

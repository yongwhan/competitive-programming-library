// SPDX-License-Identifier: MIT
#include <iostream>

#include "introductory/grid_board_constructions.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int cases;
    std::cin >> cases;
    while (cases-- > 0) {
        int rows, cols;
        std::cin >> rows >> cols;
        const auto grid = cp::fill_l_trominos(rows, cols);
        if (!grid) {
            std::cout << "NO\n";
            continue;
        }
        std::cout << "YES\n";
        for (const auto& row : *grid) std::cout << row << '\n';
    }
}

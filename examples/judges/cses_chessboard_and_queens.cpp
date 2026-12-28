// SPDX-License-Identifier: MIT
#include <array>
#include <iostream>
#include <string>

#include "introductory/exhaustive_search.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::array<std::string, 8> board;
    for (auto& row : board) {
        if (!(std::cin >> row)) return 0;
    }
    std::cout << cp::count_eight_queens(board, '*') << '\n';
}

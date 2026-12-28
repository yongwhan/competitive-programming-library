// SPDX-License-Identifier: MIT
#include <array>
#include <iostream>

#include "graphs/state_puzzles.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::array<int, 9> board;
    for (auto& value : board) std::cin >> value;
    std::cout << cp::adjacent_board_swap_distance(board) << '\n';
}

// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>

#include "graphs/knight_tour.hpp"

int main() {
    std::size_t column, row;
    if (!(std::cin >> column >> row)) return 0;
    const auto tour = cp::knight_tour(row - 1, column - 1);
    for (const auto& line : *tour) {
        for (std::size_t c = 0; c < line.size(); ++c) {
            std::cout << line[c] << (c + 1 == line.size() ? '\n' : ' ');
        }
    }
}

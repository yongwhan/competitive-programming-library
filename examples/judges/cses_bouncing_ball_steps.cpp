// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>

#include "mathematics/lattice_motion.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t q;
    std::cin >> q;
    while (q-- > 0) {
        std::uint64_t rows, cols, steps;
        std::cin >> rows >> cols >> steps;
        const auto [row, col, turns] = cp::reflected_ball_position(rows, cols, steps);
        std::cout << row + 1 << ' ' << col + 1 << ' ' << turns << '\n';
    }
}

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
        std::uint64_t rows, cols;
        std::cin >> rows >> cols;
        const auto [steps, visited] = cp::reflected_ball_cycle(rows, cols);
        std::cout << steps << ' ' << visited << '\n';
    }
}

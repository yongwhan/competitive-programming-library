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
        std::uint64_t x, y;
        std::cin >> x >> y;
        // The (2, 2) two-move routes cross the top or left edge.
        const auto distance = x == 2 && y == 2 ? 4 : cp::infinite_knight_distance(x - 1, y - 1);
        std::cout << distance << '\n';
    }
}

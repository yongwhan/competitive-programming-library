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
        std::cout << cp::infinite_knight_distance(x - 1, y - 1) << '\n';
    }
}

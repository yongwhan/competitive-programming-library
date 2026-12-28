// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>

#include "mathematics/lattice_motion.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::uint64_t row, col;
    std::cin >> row >> col;
    std::cout << cp::mex_grid_value(row - 1, col - 1) << '\n';
}

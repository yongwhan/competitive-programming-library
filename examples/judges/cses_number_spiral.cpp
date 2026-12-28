// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>

#include "introductory/integer_sequences.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    if (!(std::cin >> t)) return 0;
    while (t--) {
        std::uint64_t row, col;
        std::cin >> row >> col;
        std::cout << cp::number_spiral_value(row, col) << '\n';
    }
}

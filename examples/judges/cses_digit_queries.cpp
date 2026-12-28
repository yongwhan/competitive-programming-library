// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>

#include "introductory/integer_sequences.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    if (!(std::cin >> q)) return 0;
    while (q--) {
        std::uint64_t index;
        std::cin >> index;
        std::cout << cp::concatenated_positive_digit(index) << '\n';
    }
}

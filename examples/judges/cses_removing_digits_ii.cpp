// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>

#include "mathematics/decimal_digit_removal.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::uint64_t n;
    std::cin >> n;
    std::cout << cp::minimum_digit_subtractions(n) << '\n';
}

// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>

#include "introductory/integer_sequences.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::uint64_t n;
    if (!(std::cin >> n)) return 0;
    std::cout << cp::factorial_trailing_zeroes(n) << '\n';
}

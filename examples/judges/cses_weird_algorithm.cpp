// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>

#include "introductory/integer_sequences.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::uint64_t n;
    if (!(std::cin >> n)) return 0;
    bool first = true;
    cp::for_each_collatz_value(n, [&](std::uint64_t value) {
        if (!first) std::cout << ' ';
        std::cout << value;
        first = false;
    });
    std::cout << '\n';
}

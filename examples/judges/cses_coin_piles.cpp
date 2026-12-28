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
        std::uint64_t a, b;
        std::cin >> a >> b;
        std::cout << (cp::can_empty_coin_piles(a, b) ? "YES\n" : "NO\n");
    }
}

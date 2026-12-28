// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>

#include "graphs/state_puzzles.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    unsigned cases;
    std::cin >> cases;
    while (cases-- > 0) {
        std::uint64_t a, b, target;
        std::cin >> a >> b >> target;
        std::cout << (cp::can_measure_in_first(a, b, target) ? "YES\n" : "NO\n");
    }
}

// SPDX-License-Identifier: MIT
#include <iostream>
#include <limits>
#include <vector>

#include "mathematics/impartial_games.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    if (!(std::cin >> t)) return 0;
    while (t--) {
        int n;
        std::cin >> n;
        std::vector<unsigned> piles(n);
        for (auto& pile : piles) std::cin >> pile;
        std::cout << (cp::nim_value(piles, std::numeric_limits<unsigned>::max()) != 0 ? "first\n" : "second\n");
    }
}

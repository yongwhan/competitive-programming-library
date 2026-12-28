// SPDX-License-Identifier: MIT
#include <iostream>

#include "mathematics/four_squares.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    if (!(std::cin >> t)) return 0;
    const cp::FourSquares squares;
    while (t--) {
        int n;
        std::cin >> n;
        const auto [a, b, c, d] = squares.decompose(n);
        std::cout << a << ' ' << b << ' ' << c << ' ' << d << '\n';
    }
}

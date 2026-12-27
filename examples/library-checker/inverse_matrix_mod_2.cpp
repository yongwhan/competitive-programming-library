// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>

#include "mathematics/binary_elimination.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    cp::BinaryMatrix a(n, n);
    std::string row;
    for (std::size_t i = 0; i < n; ++i) {
        std::cin >> row;
        for (std::size_t j = 0; j < n; ++j)
            if (row[j] == '1') a.set(i, j);
    }
    if (const auto inverse = cp::binary_inverse(a)) {
        for (std::size_t i = 0; i < n; ++i) {
            for (std::size_t j = 0; j < n; ++j) row[j] = inverse->test(i, j) ? '1' : '0';
            std::cout << row << '\n';
        }
    } else {
        std::cout << "-1\n";
    }
}

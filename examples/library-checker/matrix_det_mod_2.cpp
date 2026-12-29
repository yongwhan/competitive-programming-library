// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>
#include <utility>

#include "mathematics/binary_elimination.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    cp::BinaryMatrix matrix(n, n);
    std::string row;
    for (std::size_t i = 0; i < n; ++i) {
        std::cin >> row;
        for (std::size_t j = 0; j < n; ++j) {
            if (row[j] == '1') matrix.set(i, j);
        }
    }
    // The only nonzero determinant over F2 is one.
    std::cout << (cp::binary_rank(std::move(matrix)) == n) << '\n';
}

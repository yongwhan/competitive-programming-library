// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>
#include <utility>

#include "mathematics/binary_elimination.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    if (!(std::cin >> n >> m)) return 0;
    if (!n || !m) {
        std::cout << "0\n";
        return 0;
    }
    cp::BinaryMatrix a(n, m);
    std::string row;
    for (std::size_t i = 0; i < n; ++i) {
        std::cin >> row;
        for (std::size_t j = 0; j < m; ++j)
            if (row[j] == '1') a.set(i, j);
    }
    std::cout << cp::binary_rank(std::move(a)) << '\n';
}

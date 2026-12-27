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
    cp::BinaryMatrix a(n, m + 1);
    std::string row;
    for (std::size_t i = 0; i < n; ++i) {
        std::cin >> row;
        for (std::size_t j = 0; j < m; ++j)
            if (row[j] == '1') a.set(i, j);
    }
    std::cin >> row;
    for (std::size_t i = 0; i < n; ++i)
        if (row[i] == '1') a.set(i, m);
    if (const auto x = cp::solve_binary_system(std::move(a))) {
        std::cout << x->rows() - 1 << '\n';
        row.resize(m);
        for (std::size_t i = 0; i < x->rows(); ++i) {
            for (std::size_t j = 0; j < m; ++j) row[j] = x->test(i, j) ? '1' : '0';
            std::cout << row << '\n';
        }
    } else {
        std::cout << "-1\n";
    }
}

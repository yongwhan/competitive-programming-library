// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>

#include "mathematics/modular_elimination.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m, root;
    if (!(std::cin >> n >> m >> root)) return 0;
    constexpr std::uint32_t modulus = 998244353;
    cp::ResidueMatrix minor(n - 1, cp::ResidueMatrix::value_type(n - 1));
    const auto index = [root](std::size_t vertex) { return vertex - (vertex > root); };

    // Rows are destinations, so this cofactor counts trees pointing away from root.
    for (std::size_t i = 0; i < m; ++i) {
        std::size_t from, to;
        std::cin >> from >> to;
        if (from == to || to == root) continue;
        auto& row = minor[index(to)];
        ++row[index(to)];
        if (from != root) {
            auto& cell = row[index(from)];
            cell = cell == 0 ? modulus - 1 : cell - 1;
        }
    }
    std::cout << cp::modular_determinant(std::move(minor), modulus) << '\n';
}

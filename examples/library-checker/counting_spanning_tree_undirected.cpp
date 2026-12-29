// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>

#include "mathematics/modular_elimination.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    if (!(std::cin >> n >> m)) return 0;
    constexpr std::uint32_t modulus = 998244353;
    const auto excluded = n - 1;
    cp::ResidueMatrix minor(excluded, cp::ResidueMatrix::value_type(excluded));
    const auto subtract = [](std::uint32_t& cell) {
        cell = cell == 0 ? modulus - 1 : cell - 1;
    };

    for (std::size_t i = 0; i < m; ++i) {
        std::size_t a, b;
        std::cin >> a >> b;
        if (a == b) continue;
        if (a != excluded) ++minor[a][a];
        if (b != excluded) ++minor[b][b];
        if (a != excluded && b != excluded) {
            subtract(minor[a][b]);
            subtract(minor[b][a]);
        }
    }
    std::cout << cp::modular_determinant(std::move(minor), modulus) << '\n';
}

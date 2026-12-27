// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "mathematics/modular_elimination.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    if (!(std::cin >> n >> m)) return 0;
    cp::ResidueMatrix a(n, std::vector<std::uint32_t>(m));
    for (auto& row : a)
        for (auto& x : row) std::cin >> x;
    std::cout << cp::modular_rank(std::move(a)) << '\n';
}

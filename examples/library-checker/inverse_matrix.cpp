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

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    cp::ResidueMatrix a(n, std::vector<std::uint32_t>(n));
    for (auto& row : a)
        for (auto& x : row) std::cin >> x;
    if (const auto inverse = cp::modular_inverse(std::move(a))) {
        for (const auto& row : *inverse)
            for (std::size_t j = 0; j < n; ++j)
                std::cout << row[j] << (j + 1 == n ? '\n' : ' ');
    } else {
        std::cout << "-1\n";
    }
}

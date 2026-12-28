// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include "mathematics/modular_elimination.hpp"
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    if (!(std::cin >> n >> m)) return 0;
    cp::ResidueMatrix augmented(n, std::vector<std::uint32_t>(m + 1));
    for (auto& row : augmented) {
        for (auto& value : row) std::cin >> value;
    }
    const auto solution = cp::solve_modular_system<1'000'000'007>(std::move(augmented), m);
    if (!solution) {
        std::cout << "-1\n";
        return 0;
    }
    for (std::size_t i = 0; i < m; ++i) {
        std::cout << solution->particular[i] << (i + 1 == m ? '\n' : ' ');
    }
}

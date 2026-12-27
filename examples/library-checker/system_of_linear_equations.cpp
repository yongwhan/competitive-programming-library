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
    cp::ResidueMatrix a(n, std::vector<std::uint32_t>(m + 1));
    for (auto& row : a)
        for (std::size_t j = 0; j < m; ++j) std::cin >> row[j];
    for (auto& row : a) std::cin >> row[m];
    const auto result = cp::solve_modular_system(std::move(a), m);
    if (!result) {
        std::cout << "-1\n";
        return 0;
    }
    const auto print = [](const auto& row) {
        for (std::size_t i = 0; i < row.size(); ++i)
            std::cout << (i ? " " : "") << row[i];
        std::cout << '\n';
    };
    std::cout << result->kernel.size() << '\n';
    print(result->particular);
    for (const auto& row : result->kernel) print(row);
}

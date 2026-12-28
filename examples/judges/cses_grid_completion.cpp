// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

#include "mathematics/grid_counting.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    constexpr std::uint32_t mod = 1'000'000'007;
    std::size_t n;
    std::cin >> n;
    std::vector<std::string> grid(n);
    for (auto& row : grid) std::cin >> row;
    std::cout << cp::two_permutation_grid_completions<mod>(grid) << '\n';
}

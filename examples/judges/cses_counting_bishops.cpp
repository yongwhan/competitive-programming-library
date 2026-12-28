// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>

#include "mathematics/grid_counting.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    constexpr std::uint32_t mod = 1'000'000'007;
    std::size_t n, k;
    std::cin >> n >> k;
    std::cout << cp::nonattacking_bishop_placements<mod>(n, k) << '\n';
}

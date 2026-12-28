// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>

#include "mathematics/permutation_counting.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    constexpr std::uint32_t mod = 1'000'000'007;
    std::size_t n;
    std::cin >> n;
    const auto counts = cp::eulerian_distribution<mod>(n);
    for (std::size_t i = 0; i < counts.size(); ++i) {
        if (i != 0) std::cout << ' ';
        std::cout << counts[i];
    }
    std::cout << '\n';
}

// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>

#include "mathematics/combinatorial_distributions.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    constexpr std::uint32_t mod = 1'000'000'007;
    std::size_t n;
    std::cin >> n;
    const auto counts = cp::functional_component_distribution<mod>(n);
    for (std::size_t i = 1; i <= n; ++i) std::cout << counts[i] << '\n';
}

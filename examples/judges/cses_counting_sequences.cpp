// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>

#include "mathematics/combinatorial_distributions.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    constexpr std::uint32_t mod = 1'000'000'007;
    std::size_t n, k;
    std::cin >> n >> k;
    std::cout << cp::surjective_sequence_count<mod>(n, k) << '\n';
}

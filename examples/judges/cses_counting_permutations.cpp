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
    std::cout << cp::permutations_without_consecutive_neighbors<mod>(n) << '\n';
}

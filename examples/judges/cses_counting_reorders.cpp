// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include <string>

#include "mathematics/permutation_counting.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    constexpr std::uint32_t mod = 1'000'000'007;
    std::string text;
    std::cin >> text;
    std::cout << cp::reorders_without_equal_neighbors<mod>(text) << '\n';
}

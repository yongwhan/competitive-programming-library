// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include <string>

#include "dynamic-programming/equal_pair_removals.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    constexpr std::uint32_t mod = 1'000'000'007;
    std::string text;
    std::cin >> text;
    std::cout << cp::adjacent_pair_removal_count<mod>(text) << '\n';
}

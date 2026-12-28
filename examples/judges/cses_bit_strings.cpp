// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>

#include "mathematics/modular_power.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::uint64_t n;
    if (!(std::cin >> n)) return 0;
    std::cout << cp::modular_power<1'000'000'007>(2, n) << '\n';
}

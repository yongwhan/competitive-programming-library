// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include "mathematics/modular_power.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    while (n--) {
        std::uint32_t a, b;
        std::cin >> a >> b;
        std::cout << cp::modular_power<1'000'000'007>(a, b) << '\n';
    }
}

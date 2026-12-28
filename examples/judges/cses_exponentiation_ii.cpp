// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include "mathematics/modular_power.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    constexpr std::uint32_t mod = 1'000'000'007;
    while (n--) {
        std::uint32_t a, b, c;
        std::cin >> a >> b >> c;
        // Check the exponent itself when the outer base is zero.
        const auto exponent = cp::modular_power<mod - 1>(b, c);
        std::cout << (a == 0 ? (b == 0 && c != 0 ? 1 : 0)
                            : cp::modular_power<mod>(a, exponent)) << '\n';
    }
}

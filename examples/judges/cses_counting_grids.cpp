// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include "mathematics/modular_power.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::uint64_t n;
    if (!(std::cin >> n)) return 0;
    constexpr std::uint32_t mod = 1'000'000'007;
    const auto cells = n * n;
    const auto quarter_turn = cp::modular_power<mod>(2, cells / 4 + n % 2);
    const auto half_turn = cp::modular_power<mod>(2, cells / 2 + n % 2);
    const auto identity = cp::modular_power<mod>(2, cells);
    const auto total = identity + std::uint64_t{half_turn} + 2ULL * quarter_turn;
    std::cout << total % mod * cp::modular_power<mod>(4, mod - 2) % mod << '\n';
}

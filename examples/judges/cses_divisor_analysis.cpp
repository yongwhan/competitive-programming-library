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
    std::uint64_t count = 1, sum = 1, product = 1, exponent_count = 1;
    for (int i = 0; i < n; ++i) {
        std::uint64_t p, e;
        std::cin >> p >> e;
        const auto numerator = (cp::modular_power<mod>(p, e + 1) + mod - 1) % mod;
        sum = sum * numerator % mod * cp::modular_power<mod>(p - 1, mod - 2) % mod;
        // Each old divisor appears e+1 times. Each p^j appears exponent_count times.
        const auto triangular = (e * (e + 1) / 2) % (mod - 1);
        const auto exponent = triangular * exponent_count % (mod - 1);
        product = std::uint64_t{cp::modular_power<mod>(product, e + 1)}
                  * cp::modular_power<mod>(p, exponent) % mod;
        count = count * (e + 1) % mod;
        exponent_count = exponent_count * (e + 1) % (mod - 1);
    }
    std::cout << count << ' ' << sum << ' ' << product << '\n';
}

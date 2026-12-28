// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include "mathematics/modular_power.hpp"
#include "mathematics/prime_sieve.hpp"

int totient(int n, const cp::PrimeSieve& sieve) {
    int result = n;
    while (n > 1) {
        const int p = sieve.smallest_prime_factor(n);
        result -= result / p;
        do { n /= p; } while (n % p == 0);
    }
    return result;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, colors;
    if (!(std::cin >> n >> colors)) return 0;
    constexpr std::uint32_t mod = 1'000'000'007;
    const cp::PrimeSieve sieve(n);
    std::uint64_t total = 0;
    for (int d = 1; d * d <= static_cast<std::int64_t>(n); ++d) {
        if (n % d != 0) continue;
        total += std::uint64_t{cp::modular_power<mod>(colors, n / d)} * totient(d, sieve) % mod;
        if (d != n / d) {
            total += std::uint64_t{cp::modular_power<mod>(colors, d)} * totient(n / d, sieve) % mod;
        }
    }
    std::cout << total % mod * cp::modular_power<mod>(n, mod - 2) % mod << '\n';
}

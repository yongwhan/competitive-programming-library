// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "mathematics/modular_power.hpp"
#include "mathematics/prime_binomial.hpp"
#include "numerical-algorithms/modular_convolution.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    constexpr std::uint32_t modulus = 998244353;
    const cp::PrimeBinomial factorials(modulus, n);
    std::vector<std::uint32_t> powers(n + 1), alternating(n + 1);
    // Inclusion-exclusion on the empty blocks, divided by k! to unlabel the blocks.
    for (std::size_t i = 0; i <= n; ++i) {
        const auto inverse = factorials.inverse_factorial(i);
        powers[i] = std::uint64_t{inverse} * cp::modular_power<modulus>(
            static_cast<std::uint32_t>(i), n) % modulus;
        alternating[i] = i % 2 == 0 ? inverse : modulus - inverse;
    }
    const auto stirling = cp::convolve_mod(powers, alternating);
    for (std::size_t i = 0; i <= n; ++i) {
        std::cout << stirling[i] << (i == n ? '\n' : ' ');
    }
}

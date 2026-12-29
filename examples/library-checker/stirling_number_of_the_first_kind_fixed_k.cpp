// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "mathematics/prime_binomial.hpp"
#include "numerical-algorithms/formal_power_series.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, k;
    if (!(std::cin >> n >> k)) return 0;
    constexpr std::uint32_t mod = 998244353;
    const cp::PrimeBinomial factorials(mod, n + 1);
    const auto count = n - k + 1;
    std::vector<std::uint32_t> series(count);
    // Raise the normalized series log(1+x) / x to k before restoring x^k/k!.
    for (std::size_t i = 0; i < count; ++i) {
        const auto inverse = std::uint64_t{factorials.factorial(i)} * factorials.inverse_factorial(i + 1) % mod;
        series[i] = i % 2 == 0 ? inverse : mod - inverse;
    }
    const auto power = cp::pow_formal_power_series(series, k, count);
    const auto scale = factorials.inverse_factorial(k);
    for (std::size_t i = 0; i < count; ++i) {
        const auto answer = std::uint64_t{power[i]} * scale % mod * factorials.factorial(i + k) % mod;
        std::cout << answer << (i + 1 == count ? '\n' : ' ');
    }
}

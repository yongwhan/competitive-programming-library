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
    // Raise the normalized series (exp(x) - 1) / x to k before restoring x^k/k!.
    for (std::size_t i = 0; i < count; ++i) {
        series[i] = factorials.inverse_factorial(i + 1);
    }
    const auto power = cp::pow_formal_power_series(series, k, count);
    const auto scale = factorials.inverse_factorial(k);
    for (std::size_t i = 0; i < count; ++i) {
        const auto answer = std::uint64_t{power[i]} * scale % mod * factorials.factorial(i + k) % mod;
        std::cout << answer << (i + 1 == count ? '\n' : ' ');
    }
}

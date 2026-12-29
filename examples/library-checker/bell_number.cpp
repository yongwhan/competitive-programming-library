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

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    constexpr std::uint32_t modulus = 998244353;
    const cp::PrimeBinomial factorials(modulus, n);
    // The exponential generating function for set partitions is exp(exp(x) - 1).
    std::vector<std::uint32_t> nonempty_blocks(n + 1);
    for (std::size_t i = 1; i <= n; ++i) nonempty_blocks[i] = factorials.inverse_factorial(i);
    const auto series = cp::exp_formal_power_series(nonempty_blocks, n + 1);
    for (std::size_t i = 0; i <= n; ++i) {
        const auto answer = std::uint64_t{series[i]} * factorials.factorial(i) % modulus;
        std::cout << answer << (i == n ? '\n' : ' ');
    }
}

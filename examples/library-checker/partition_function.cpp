// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "numerical-algorithms/formal_power_series.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    constexpr std::uint32_t modulus = 998244353;
    // Euler's pentagonal number theorem gives the reciprocal partition series.
    std::vector<std::uint32_t> euler(n + 1);
    euler[0] = 1;
    for (std::size_t k = 1; k * (3 * k - 1) / 2 <= n; ++k) {
        const auto lower = k * (3 * k - 1) / 2;
        const auto upper = lower + k;
        const auto sign = k % 2 == 0 ? 1U : modulus - 1;
        euler[lower] = sign;
        if (upper <= n) euler[upper] = sign;
    }
    const auto partitions = cp::invert_formal_power_series(euler, n + 1);
    for (std::size_t i = 0; i <= n; ++i) {
        std::cout << partitions[i] << (i == n ? '\n' : ' ');
    }
}

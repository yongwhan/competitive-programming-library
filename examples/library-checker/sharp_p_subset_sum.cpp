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

    std::size_t n, limit;
    if (!(std::cin >> n >> limit)) return 0;
    std::vector<std::uint32_t> frequency(limit + 1);
    for (std::size_t i = 0; i < n; ++i) {
        std::size_t value;
        std::cin >> value;
        ++frequency[value];
    }

    constexpr std::uint64_t mod = 998244353;
    // The logarithm of the subset generating function sums log(1+x^s).
    std::vector<std::uint32_t> logarithm(limit + 1);
    for (std::size_t value = 1; value <= limit; ++value) {
        if (frequency[value] == 0) continue;
        const auto weight = std::uint64_t{frequency[value]} * value % mod;
        for (std::size_t degree = value; degree <= limit; degree += value) {
            logarithm[degree] = (logarithm[degree] + (degree / value % 2 ? weight : mod - weight)) % mod;
        }
    }
    const cp::PrimeBinomial factorials(mod, limit);
    for (std::size_t degree = 1; degree <= limit; ++degree) {
        logarithm[degree] = std::uint64_t{logarithm[degree]} * factorials.factorial(degree - 1) % mod *
            factorials.inverse_factorial(degree) % mod;
    }
    const auto answers = cp::exp_formal_power_series(logarithm, limit + 1);
    for (std::size_t degree = 1; degree <= limit; ++degree) {
        std::cout << answers[degree] << (degree == limit ? '\n' : ' ');
    }
}

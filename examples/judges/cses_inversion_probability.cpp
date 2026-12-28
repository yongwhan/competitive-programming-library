// SPDX-License-Identifier: MIT
#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include "mathematics/exact_decimal_ratio.hpp"
#include "mathematics/prime_sieve.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    using Count = cp::DecimalCount<12>;
    Count denominator(1);
    const cp::PrimeSieve sieve(100);
    for (const auto p : sieve.primes()) {
        unsigned power = p;
        while (power * p <= 100) power *= p;
        denominator *= power * power;
    }
    std::array<std::uint32_t, 100> limits{};
    Count numerator;
    for (int i = 0; i < n; ++i) {
        std::cin >> limits[i];
        for (int j = 0; j < i; ++j) {
            const auto a = limits[j], b = limits[i];
            const auto smaller = std::min(a, b);
            const auto favorable = smaller * (smaller - 1) / 2 + (a - smaller) * smaller;
            auto term = denominator;
            term /= a * b;
            term *= favorable;
            numerator += term;
        }
    }
    std::cout << cp::ratio_decimal_six(numerator, denominator, n * (n - 1) / 2) << '\n';
}

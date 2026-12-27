// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "mathematics/prime_binomial.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t tests;
    std::uint32_t prime;
    if (!(std::cin >> tests >> prime)) {
        return 0;
    }
    std::vector<std::pair<std::uint32_t, std::uint32_t>> queries(tests);
    std::uint32_t limit = 0;
    for (auto& [n, k] : queries) {
        std::cin >> n >> k;
        limit = std::max(limit, n);
    }
    const cp::PrimeBinomial binomial(prime, limit);
    for (const auto& [n, k] : queries) {
        std::cout << binomial.choose(n, k) << '\n';
    }
}

// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "mathematics/prime_sieve.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n;
    if (!(std::cin >> n)) {
        return 0;
    }
    std::vector<std::uint32_t> queries(n);
    std::uint32_t limit = 0;
    for (auto& query : queries) {
        std::cin >> query;
        limit = std::max(limit, query);
    }
    const cp::PrimeSieve sieve(limit);
    for (const auto query : queries) {
        std::cout << sieve.divisor_count(query) << '\n';
    }
}

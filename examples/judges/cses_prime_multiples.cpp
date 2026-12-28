// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include <vector>
#include <utility>

#include "mathematics/divisibility_counts.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::int64_t n;
    int k;
    if (!(std::cin >> n >> k)) return 0;
    std::vector<std::int64_t> primes(k);
    for (auto& p : primes) std::cin >> p;
    std::cout << cp::count_prime_multiples(n, std::move(primes)) << '\n';
}

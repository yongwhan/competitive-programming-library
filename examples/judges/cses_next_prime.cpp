// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include "mathematics/prime_sieve.hpp"

bool is_prime(std::int64_t n, const cp::PrimeSieve& sieve) {
    // Trial divisors through sqrt(n) suffice for these 10^12-sized queries.
    for (const std::int64_t p : sieve.primes()) {
        if (p * p > n) break;
        if (n % p == 0) return false;
    }
    return true;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    if (!(std::cin >> t)) return 0;
    // 1000000000039 is prime, so even the largest query has an answer below (1000001)^2.
    const cp::PrimeSieve sieve(1'000'001);
    while (t--) {
        std::int64_t n;
        std::cin >> n;
        if (n == 1) {
            std::cout << "2\n";
            continue;
        }
        n += n % 2 ? 2 : 1;
        while (!is_prime(n, sieve)) n += 2;
        std::cout << n << '\n';
    }
}

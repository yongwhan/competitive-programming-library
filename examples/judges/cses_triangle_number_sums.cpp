// SPDX-License-Identifier: MIT
#include <cmath>
#include <cstdint>
#include <iostream>
#include "mathematics/prime_sieve.hpp"

bool is_two_squares(std::int64_t n, const cp::PrimeSieve& sieve) {
    for (const std::int64_t p : sieve.primes()) {
        if (p * p > n) break;
        if (n % p != 0) continue;
        int exponent = 0;
        do {
            n /= p;
            ++exponent;
        } while (n % p == 0);
        if (p % 4 == 3 && exponent % 2 != 0) return false;
    }
    return n % 4 != 3;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    if (!(std::cin >> t)) return 0;
    const cp::PrimeSieve sieve(2'828'428);
    while (t--) {
        std::int64_t n;
        std::cin >> n;
        const auto odd_square = 8 * n + 1;
        const auto root = static_cast<std::int64_t>(std::sqrt(odd_square));
        if (root * root == odd_square) {
            std::cout << "1\n";
        } else {
            // A sum of two triangles corresponds to two odd squares summing to 8n+2.
            std::cout << (is_two_squares(8 * n + 2, sieve) ? 2 : 3) << '\n';
        }
    }
}

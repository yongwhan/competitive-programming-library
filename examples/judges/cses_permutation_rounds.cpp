// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstdint>
#include <iostream>
#include "mathematics/modular_power.hpp"
#include "mathematics/prime_sieve.hpp"
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<int> permutation(n);
    for (auto& x : permutation) {
        std::cin >> x;
        --x;
    }
    const cp::PrimeSieve sieve(n);
    std::vector<int> prime_exponent(n + 1);
    std::vector<bool> seen(n);
    for (int start = 0; start < n; ++start) {
        if (seen[start]) continue;
        int length = 0;
        for (int i = start; !seen[i]; i = permutation[i]) {
            seen[i] = true;
            ++length;
        }
        while (length > 1) {
            const int p = sieve.smallest_prime_factor(length);
            int exponent = 0;
            do {
                length /= p;
                ++exponent;
            } while (length % p == 0);
            prime_exponent[p] = std::max(prime_exponent[p], exponent);
        }
    }
    constexpr std::uint32_t mod = 1'000'000'007;
    std::uint64_t answer = 1;
    for (const auto p : sieve.primes()) {
        if (prime_exponent[p]) answer = answer * cp::modular_power<mod>(p, prime_exponent[p]) % mod;
    }
    std::cout << answer << '\n';
}

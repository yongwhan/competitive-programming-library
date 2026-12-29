// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <unordered_map>
#include <vector>

#include "mathematics/divisibility_counts.hpp"
#include "mathematics/prime_sieve.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::uint64_t n;
    if (!(std::cin >> n)) return 0;
    const auto limit = static_cast<std::uint32_t>(std::min<std::uint64_t>(n, 1'000'000));
    const cp::PrimeSieve sieve(limit);
    constexpr std::uint64_t mod = 998244353;
    std::vector<std::uint32_t> prefix(limit + 1);
    if (limit >= 1) prefix[1] = 1;
    for (std::uint32_t i = 2; i <= limit; ++i) {
        const auto prime = sieve.smallest_prime_factor(i);
        const auto rest = i / prime;
        prefix[i] = prefix[rest] * (rest % prime == 0 ? prime : prime - 1);
    }
    for (std::uint32_t i = 1; i <= limit; ++i) prefix[i] = (prefix[i - 1] + prefix[i]) % mod;

    std::unordered_map<std::uint64_t, std::uint32_t> memo;
    const auto solve = [&](const auto& self, std::uint64_t bound) -> std::uint32_t {
        if (bound <= limit) return prefix[bound];
        if (const auto found = memo.find(bound); found != memo.end()) return found->second;
        // The divisor sum of phi is the identity function.
        auto result = bound % mod * ((bound + 1) % mod) % mod * ((mod + 1) / 2) % mod;
        cp::for_each_floor_quotient_range(bound, [&](auto left, auto right, auto quotient) {
            if (left == 1) return;
            const auto contribution = (right - left + 1) % mod * self(self, quotient) % mod;
            result = (result + mod - contribution) % mod;
        });
        memo.emplace(bound, result);
        return result;
    };
    std::cout << solve(solve, n) << '\n';
}

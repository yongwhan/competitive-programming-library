// SPDX-License-Identifier: MIT
#ifndef CP_DIVISIBILITY_COUNTS_HPP
#define CP_DIVISIBILITY_COUNTS_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <vector>

#include "mathematics/prime_sieve.hpp"

namespace cp {

// frequency[x] counts occurrences of x. Index 0 is ignored.
inline int greatest_shared_divisor(const std::vector<int>& frequency) {
    for (int d = static_cast<int>(frequency.size()) - 1; d >= 1; --d) {
        int count = 0;
        for (std::size_t x = d; x < frequency.size(); x += d) {
            count += frequency[x];
            if (count >= 2) return d;
        }
    }
    return 0;
}

enum class DivisibilityConvolution { Gcd, Lcm };

// Sum a[i] * b[j] over pairs with gcd(i,j) or lcm(i,j) equal to each index.
// Inputs have the same size. Index zero is ignored and stays zero in the result.
// Products with lcm beyond the represented range do not contribute.
template<std::uint32_t Mod = 998244353>
std::vector<std::uint32_t> divisibility_convolution(
    std::vector<std::uint32_t> a, std::vector<std::uint32_t> b, DivisibilityConvolution operation) {
    static_assert(Mod >= 2);
    assert(a.size() == b.size());
    if (a.empty()) return a;
    const auto n = static_cast<std::uint32_t>(a.size() - 1);
    assert(n == a.size() - 1);
    const PrimeSieve sieve(n);
    const bool gcd = operation == DivisibilityConvolution::Gcd;

    const auto transform = [&](std::vector<std::uint32_t>& values, bool inverse) {
        for (const auto prime : sieve.primes()) {
            const auto update = [&](std::size_t divisor) {
                auto& low = values[divisor];
                auto& high = values[divisor * prime];
                auto& target = gcd ? low : high;
                const auto source = gcd ? high : low;
                if (inverse) {
                    target = target >= source ? target - source : Mod - (source - target);
                } else {
                    target = (std::uint64_t{target} + source) % Mod;
                }
            };
            // Follow the prime-power chains for sums, and undo them in reverse order.
            if (gcd != inverse) {
                for (std::size_t i = n / prime; i > 0; --i) update(i);
            } else {
                for (std::size_t i = 1; i <= n / prime; ++i) update(i);
            }
        }
    };

    a[0] = 0;
    for (std::size_t i = 1; i < a.size(); ++i) {
        a[i] %= Mod;
        b[i] %= Mod;
    }
    transform(a, false);
    transform(b, false);
    for (std::size_t i = 1; i < a.size(); ++i) {
        a[i] = std::uint64_t{a[i]} * b[i] % Mod;
    }
    transform(a, true);
    return a;
}

namespace divisibility_detail {

inline std::int64_t covered(const std::vector<std::int64_t>& primes,
                            std::size_t start, std::int64_t bound) {
    std::int64_t count = 0;
    for (auto i = start; i < primes.size() && primes[i] <= bound; ++i) {
        const auto multiples = bound / primes[i];
        count += multiples - covered(primes, i + 1, multiples);
    }
    return count;
}

}  // namespace divisibility_detail

// Count positive integers <= bound divisible by at least one of the distinct primes.
inline std::int64_t count_prime_multiples(std::int64_t bound, std::vector<std::int64_t> primes) {
    std::sort(primes.begin(), primes.end());
    return divisibility_detail::covered(primes, 0, bound);
}

// Emit inclusive positive-index ranges [left, right] with constant floor(n / i).
template<class Emit>
void for_each_floor_quotient_range(std::uint64_t n, Emit emit) {
    for (std::uint64_t left = 1; left <= n;) {
        const auto quotient = n / left;
        const auto right = n / quotient;
        emit(left, right, quotient);
        if (right == n) break;
        left = right + 1;
    }
}

// Sum of the positive divisors of all integers in [1,n], modulo mod.
inline std::int64_t summatory_divisors_mod(std::int64_t n, std::int64_t mod) {
    assert(0 <= n && n <= 1'000'000'000'000'000'000LL);
    assert(0 < mod && mod <= 3'000'000'000LL);
    std::int64_t answer = 0;
    for_each_floor_quotient_range(n, [&](std::uint64_t left, std::uint64_t right, std::uint64_t quotient) {
        auto count = static_cast<std::int64_t>(right - left + 1);
        auto endpoints = static_cast<std::int64_t>(left + right);
        if (count % 2 == 0) count /= 2;
        else endpoints /= 2;
        const auto sum = (count % mod) * (endpoints % mod) % mod;
        answer = (answer + sum * (static_cast<std::int64_t>(quotient) % mod)) % mod;
    });
    return answer;
}

}  // namespace cp
#endif

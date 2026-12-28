// SPDX-License-Identifier: MIT
#ifndef CP_DIVISIBILITY_COUNTS_HPP
#define CP_DIVISIBILITY_COUNTS_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <vector>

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

// Sum of the positive divisors of all integers in [1,n], modulo mod.
inline std::int64_t summatory_divisors_mod(std::int64_t n, std::int64_t mod) {
    assert(0 <= n && n <= 1'000'000'000'000'000'000LL);
    assert(0 < mod && mod <= 3'000'000'000LL);
    std::int64_t answer = 0;
    for (std::int64_t left = 1; left <= n;) {
        const auto quotient = n / left;
        const auto right = n / quotient;
        auto count = right - left + 1;
        auto endpoints = left + right;
        if (count % 2 == 0) count /= 2;
        else endpoints /= 2;
        const auto sum = (count % mod) * (endpoints % mod) % mod;
        answer = (answer + sum * (quotient % mod)) % mod;
        left = right + 1;
    }
    return answer;
}

}  // namespace cp
#endif

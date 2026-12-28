// SPDX-License-Identifier: MIT
#ifndef CP_PERMUTATION_CONSTRUCTIONS_HPP
#define CP_PERMUTATION_CONSTRUCTIONS_HPP

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <vector>

#include "mathematics/prime_sieve.hpp"

namespace cp {

// Values run from 1 to n. The inversion count must be attainable.
inline std::vector<int> permutation_with_inversions(int n, std::int64_t inversions) {
    assert(n >= 1 && 0 <= inversions && inversions <= std::int64_t{n} * (n - 1) / 2);
    std::vector<int> result;
    result.reserve(n);
    while (n > 1 && inversions >= n - 1) {
        inversions -= n - 1;
        result.push_back(n--);
    }
    const auto pivot = static_cast<int>(inversions) + 1;
    result.push_back(pivot);
    for (int value = 1; value <= n; ++value) {
        if (value != pivot) result.push_back(value);
    }
    return result;
}

// Construct a permutation with max(LIS, LDS) equal to length.
inline std::optional<std::vector<int>> permutation_with_monotone_length(int n, int length) {
    assert(n >= 1 && 1 <= length && length <= n);
    if (std::int64_t{length} * length < n) return std::nullopt;
    std::vector<int> result;
    result.reserve(n);
    for (int begin = 0; begin < n;) {
        const int end = begin + std::min(length, n - begin);
        for (int value = end; value > begin; --value) result.push_back(value);
        begin = end;
    }
    return result;
}

// Both inputs must be permutations of 1..n and differ in every position.
inline std::optional<std::vector<int>> permutation_avoiding_two(
        const std::vector<int>& first, const std::vector<int>& second) {
    const auto n = first.size();
    assert(n != 0 && second.size() == n);
    std::vector<int> result(n);
    std::iota(result.begin(), result.end(), 1);
    const auto allowed = [&](std::size_t index, int value) {
        return value != first[index] && value != second[index];
    };
    if (n < 5) {
        do {
            std::size_t i = 0;
            while (i < n && allowed(i, result[i])) ++i;
            if (i == n) return result;
        } while (std::next_permutation(result.begin(), result.end()));
        return std::nullopt;
    }
    for (std::size_t i = 0; i < n; ++i) {
        if (allowed(i, result[i])) continue;
        // At most four indices fail one of the two tests, including i.
        for (std::size_t j = 0; j < 5; ++j) {
            if (allowed(i, result[j]) && allowed(j, result[i])) {
                std::swap(result[i], result[j]);
                break;
            }
        }
    }
    return result;
}

// Return b with i + b[i-1] prime for every i in 1..n.
inline std::vector<int> prime_sum_permutation(int n) {
    assert(n >= 1 && n <= std::numeric_limits<int>::max() / 2);
    const PrimeSieve sieve(2u * n);
    const auto& primes = sieve.primes();
    auto next = primes.size() - 1;
    std::vector<int> result(n);
    for (int end = n; end > 0;) {
        while (next > 0 && primes[next - 1] > static_cast<std::uint32_t>(end)) --next;
        const auto prime = static_cast<int>(primes[next]);
        const int begin = prime - end;
        for (int value = begin; value <= end; ++value) result[value - 1] = prime - value;
        end = begin - 1;
    }
    return result;
}

}  // namespace cp
#endif

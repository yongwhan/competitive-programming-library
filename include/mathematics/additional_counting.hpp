// SPDX-License-Identifier: MIT
#ifndef CP_ADDITIONAL_COUNTING_HPP
#define CP_ADDITIONAL_COUNTING_HPP

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <utility>
#include <vector>

#include "mathematics/binary_elimination.hpp"
#include "mathematics/modular_matrix.hpp"
#include "mathematics/modular_power.hpp"
#include "mathematics/prime_sieve.hpp"

namespace cp {

// Median of the n x n multiplication table, with n positive and odd.
inline std::uint64_t multiplication_table_median(unsigned n) {
    assert(n > 0 && n % 2 != 0);
    const auto rank = (std::uint64_t{n} * n + 1) / 2;
    std::uint64_t low = 1, high = rank;
    while (low < high) {
        const auto middle = low + (high - low) / 2;
        const auto full = middle / n;
        auto count = full * n;
        for (auto row = full + 1; row <= n && count < rank; ++row) count += middle / row;
        if (count < rank) low = middle + 1;
        else high = middle;
    }
    return low;
}

// Count arrays of length at least two with every adjacent LCM equal to lcm <= 10^9.
template<std::uint32_t Mod>
std::uint32_t adjacent_lcm_array_count(std::uint64_t length, std::uint32_t lcm) {
    assert(length >= 2 && 1 <= lcm && lcm <= 1'000'000'000);
    static const PrimeSieve sieve(31'623);
    std::uint64_t answer = 1 % Mod;
    const auto add_prime_power = [&](std::uint32_t exponent) {
        ModularMatrix<Mod> transition(2);
        transition(0, 0) = transition(0, 1) = 1 % Mod;
        transition(1, 0) = exponent % Mod;
        const auto result = transition.pow(length - 1);
        const auto high = (std::uint64_t{result(0, 0)} + std::uint64_t{result(0, 1)} * (exponent % Mod)) % Mod;
        const auto low = (std::uint64_t{result(1, 0)} + std::uint64_t{result(1, 1)} * (exponent % Mod)) % Mod;
        answer = answer * ((high + low) % Mod) % Mod;
    };
    for (auto prime : sieve.primes()) {
        if (prime > lcm / prime) break;
        if (lcm % prime != 0) continue;
        std::uint32_t exponent = 0;
        do {
            lcm /= prime;
            ++exponent;
        } while (lcm % prime == 0);
        add_prime_power(exponent);
    }
    if (lcm > 1) add_prime_power(1);
    return static_cast<std::uint32_t>(answer);
}

// Count subsets (including the empty subset) of small positive integers.
template<std::uint32_t Mod>
std::uint32_t square_product_subset_count(const std::vector<std::uint32_t>& values) {
    if (values.empty()) return 1 % Mod;
    const auto maximum = *std::max_element(values.begin(), values.end());
    const PrimeSieve sieve(maximum);
    std::vector<std::size_t> column(maximum + 1);
    for (std::size_t i = 0; i < sieve.primes().size(); ++i) column[sieve.primes()[i]] = i;
    BinaryMatrix parity(values.size(), sieve.primes().size());
    for (std::size_t i = 0; i < values.size(); ++i) {
        auto value = values[i];
        assert(value != 0);
        while (value > 1) {
            const auto prime = sieve.smallest_prime_factor(value);
            bool odd = false;
            do {
                value /= prime;
                odd = !odd;
            } while (value % prime == 0);
            if (odd) parity.set(i, column[prime]);
        }
    }
    return modular_power<Mod>(2, values.size() - binary_rank(std::move(parity)));
}

// Count nonempty indexed subsets of integers with a specified average.
template<std::uint32_t Mod>
std::uint32_t subsets_with_average(const std::vector<int>& values, int target) {
    static_assert(Mod > 1);
    std::array<std::vector<std::size_t>, 2> differences;
    std::array<std::size_t, 2> sums{};
    std::size_t zero = 0;
    for (auto value : values) {
        const auto delta = std::int64_t{value} - target;
        if (delta == 0) {
            ++zero;
            continue;
        }
        const unsigned side = delta < 0;
        const auto magnitude = static_cast<std::size_t>(side ? -delta : delta);
        differences[side].push_back(magnitude);
        sums[side] += magnitude;
    }
    const auto limit = std::min(sums[0], sums[1]);
    const auto distribution = [&](const std::vector<std::size_t>& steps) {
        std::vector<std::uint32_t> count(limit + 1);
        count[0] = 1 % Mod;
        std::size_t end = 0;
        for (auto step : steps) {
            if (step > limit) continue;
            end = std::min(limit, end + step);
            for (auto i = end + 1; i-- > step;) {
                const auto sum = std::uint64_t{count[i]} + count[i - step];
                count[i] = static_cast<std::uint32_t>(sum < Mod ? sum : sum - Mod);
            }
        }
        return count;
    };
    const auto above = distribution(differences[0]), below = distribution(differences[1]);
    std::uint64_t ways = 0;
    for (std::size_t sum = 0; sum <= limit; ++sum) {
        ways = (ways + std::uint64_t{above[sum]} * below[sum]) % Mod;
    }
    return static_cast<std::uint32_t>((ways * modular_power<Mod>(2, zero) + Mod - 1) % Mod);
}

// Digit frequencies when writing all positive integers through n <= 10^18.
inline std::array<std::uint64_t, 10> decimal_digit_frequencies(std::uint64_t n) {
    assert(n <= 1'000'000'000'000'000'000ULL);
    std::array<std::uint64_t, 10> result{};
    for (std::uint64_t place = 1; place <= n;) {
        const auto high = (n / place) / 10;
        const auto current = (n / place) % 10;
        const auto low = n % place;
        for (unsigned digit = 0; digit < result.size(); ++digit) {
            if (digit == 0 && high == 0) continue;
            auto occurrences = (high - (digit == 0 ? 1 : 0)) * place;
            if (current > digit) occurrences += place;
            else if (current == digit) occurrences += low + 1;
            result[digit] += occurrences;
        }
        if (place > n / 10) break;
        place *= 10;
    }
    return result;
}

inline std::uint64_t last_number_with_digit_budget(std::uint64_t budget) {
    assert(budget <= 1'000'000'000'000'000'000ULL);
    std::uint64_t low = 0, high = 1'000'000'000'000'000'000ULL;
    while (low + 1 < high) {
        const auto middle = low + (high - low) / 2;
        const auto used = decimal_digit_frequencies(middle);
        if (*std::max_element(used.begin(), used.end()) <= budget) low = middle;
        else high = middle;
    }
    return low;
}

// Recover any list of n positive values from all unordered pair sums.
inline std::optional<std::vector<std::int64_t>> reconstruct_pair_sums(
        std::size_t n, std::vector<std::int64_t> sums, std::int64_t maximum_value) {
    if (n < 3 || sums.size() != n * (n - 1) / 2) return std::nullopt;
    std::sort(sums.begin(), sums.end());
    std::map<std::int64_t, std::size_t> original;
    for (auto value : sums) ++original[value];
    for (std::size_t i = 2; i < n; ++i) {
        if (i > 2 && sums[i] == sums[i - 1]) continue;
        const auto twice = sums[0] + sums[1] - sums[i];
        if (twice < 2 || twice % 2 != 0) continue;
        auto remaining = original;
        std::vector<std::int64_t> values{twice / 2};
        while (values.size() < n && !remaining.empty()) {
            const auto next = remaining.begin()->first - values.front();
            if (next < values.back() || next > maximum_value) break;
            bool valid = true;
            for (auto value : values) {
                const auto it = remaining.find(value + next);
                if (it == remaining.end()) {
                    valid = false;
                    break;
                }
                if (--it->second == 0) remaining.erase(it);
            }
            if (!valid) break;
            values.push_back(next);
        }
        if (values.size() == n && remaining.empty()) return values;
    }
    return std::nullopt;
}

}  // namespace cp
#endif

// SPDX-License-Identifier: MIT
#ifndef CP_NUMERICAL_ALGORITHMS_SUBSET_AND_SUBSTRING_DISTRIBUTIONS_HPP
#define CP_NUMERICAL_ALGORITHMS_SUBSET_AND_SUBSTRING_DISTRIBUTIONS_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <vector>

#include "numerical-algorithms/modular_convolution.hpp"

namespace cp {

// Counts nonempty subsets by their exact positive gcd. Inputs must be positive.
template<std::uint32_t Mod>
std::vector<std::uint32_t> subset_gcd_distribution(const std::vector<unsigned>& values) {
    if (values.empty()) return {0};
    const auto maximum = *std::max_element(values.begin(), values.end());
    std::vector<std::uint32_t> frequency(maximum + 1), exact(maximum + 1), powers(values.size() + 1, 1);
    for (auto value : values) ++frequency[value];
    for (std::size_t i = 1; i < powers.size(); ++i) powers[i] = 2ULL * powers[i - 1] % Mod;
    for (auto divisor = maximum; divisor; --divisor) {
        std::size_t count = 0;
        std::uint64_t proper = 0;
        for (std::size_t multiple = divisor; multiple <= maximum; multiple += divisor) {
            count += frequency[multiple];
            proper += exact[multiple];
        }
        exact[divisor] = (std::uint64_t{powers[count]} + Mod - 1 - proper % Mod) % Mod;
    }
    return exact;
}

// Counts substrings by the number of ones, including all-zero substrings.
inline std::vector<std::uint64_t> binary_substring_ones_distribution(std::string_view text) {
    std::vector<std::uint32_t> prefixes(1, 1);
    for (auto bit : text) {
        if (bit == '1') prefixes.push_back(0);
        ++prefixes.back();
    }
    const std::vector<std::uint32_t> reversed(prefixes.rbegin(), prefixes.rend());
    const auto correlation = convolve_bounded_nonnegative(prefixes, reversed);
    const auto ones = prefixes.size() - 1;
    std::vector<std::uint64_t> result(text.size() + 1);
    result[0] = (correlation[ones] - text.size() - 1) / 2;
    for (std::size_t k = 1; k <= ones; ++k) result[k] = correlation[ones + k];
    return result;
}

}  // namespace cp
#endif

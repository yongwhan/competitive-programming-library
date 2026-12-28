// SPDX-License-Identifier: MIT
#ifndef CP_MODULAR_CONVOLUTION_HPP
#define CP_MODULAR_CONVOLUTION_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include "mathematics/modular_power.hpp"
#include <utility>
#include <vector>

namespace cp {
namespace detail {

inline constexpr std::uint32_t ntt_prime_a = 998244353;
inline constexpr std::uint32_t ntt_prime_b = 469762049;
inline constexpr std::uint32_t ntt_prime_c = 1224736769;
inline constexpr std::size_t ntt_max_length = std::size_t{1} << 23;

template <std::uint32_t Mod>
constexpr std::uint32_t ntt_multiply(std::uint32_t a, std::uint32_t b) {
    return static_cast<std::uint32_t>(static_cast<std::uint64_t>(a) * b % Mod);
}

template <std::uint32_t Mod>
void ntt_transform(std::vector<std::uint32_t>& values, const std::vector<std::uint32_t>& roots) {
    const auto size = values.size();
    for (std::size_t index = 1, reversed = 0; index < size; ++index) {
        auto bit = size / 2;
        while ((reversed & bit) != 0) {
            reversed ^= bit;
            bit /= 2;
        }
        reversed ^= bit;
        if (index < reversed) {
            std::swap(values[index], values[reversed]);
        }
    }

    for (std::size_t half = 1; half < size; half *= 2) {
        for (std::size_t block = 0; block < size; block += 2 * half) {
            for (std::size_t index = 0; index < half; ++index) {
                const auto even = values[block + index];
                const auto odd = ntt_multiply<Mod>(roots[half + index], values[block + half + index]);
                const auto sum = even + odd;
                values[block + index] = sum < Mod ? sum : sum - Mod;
                values[block + half + index] = even >= odd ? even - odd : even + Mod - odd;
            }
        }
    }
}

template <std::uint32_t Mod>
std::vector<std::uint32_t> convolve_ntt_prime(
    const std::vector<std::uint32_t>& first, const std::vector<std::uint32_t>& second,
    std::uint32_t input_modulus, std::size_t padded, std::size_t output_size) {
    // All supported primes have primitive root 3.
    std::vector<std::uint32_t> roots(padded);
    for (std::size_t half = 1; half < padded; half *= 2) {
        const auto step = modular_power<Mod>(3, (Mod - 1) / static_cast<std::uint32_t>(2 * half));
        roots[half] = 1;
        for (std::size_t offset = 1; offset < half; ++offset) {
            roots[half + offset] = ntt_multiply<Mod>(roots[half + offset - 1], step);
        }
    }

    std::vector<std::uint32_t> left(padded);
    std::vector<std::uint32_t> right(padded);
    for (std::size_t i = 0; i < first.size(); ++i) {
        left[i] = (first[i] % input_modulus) % Mod;
    }
    for (std::size_t i = 0; i < second.size(); ++i) {
        right[i] = (second[i] % input_modulus) % Mod;
    }

    ntt_transform<Mod>(left, roots);
    ntt_transform<Mod>(right, roots);
    for (std::size_t i = 0; i < padded; ++i) {
        left[i] = ntt_multiply<Mod>(left[i], right[i]);
    }

    // The inverse has the same roots with negated frequency indices and a 1/n scale.
    std::reverse(left.begin() + 1, left.end());
    ntt_transform<Mod>(left, roots);
    const auto inverse_size = modular_power<Mod>(static_cast<std::uint32_t>(padded), Mod - 2);
    left.resize(output_size);
    for (auto& value : left) {
        value = ntt_multiply<Mod>(value, inverse_size);
    }
    return left;
}

inline void combine_ntt_residues(std::vector<std::uint32_t>& first,
                                 const std::vector<std::uint32_t>& second,
                                 const std::vector<std::uint32_t>& third, std::uint32_t modulus) {
    constexpr auto a = ntt_prime_a;
    constexpr auto b = ntt_prime_b;
    constexpr auto c = ntt_prime_c;
    constexpr auto ab = static_cast<std::uint64_t>(a) * b;
    constexpr auto inverse_a = modular_power<b>(a % b, b - 2);
    constexpr auto inverse_ab = modular_power<c>(static_cast<std::uint32_t>(ab % c), c - 2);
    const auto ab_mod = ab % modulus;

    for (std::size_t i = 0; i < first.size(); ++i) {
        const auto digit_b = ntt_multiply<b>((second[i] + b - first[i] % b) % b, inverse_a);
        const auto partial = first[i] + static_cast<std::uint64_t>(a) * digit_b;
        const auto digit_c = ntt_multiply<c>(
            (third[i] + c - static_cast<std::uint32_t>(partial % c)) % c, inverse_ab);
        // Evaluate the mixed-radix representation modulo the target without forming a*b*c.
        first[i] = static_cast<std::uint32_t>((partial % modulus + ab_mod * digit_c) % modulus);
    }
}

}  // namespace detail

// Exact polynomial convolution modulo a positive 32-bit modulus. Nonempty
// inputs must have output length at most 2^23. Coefficients are reduced on input.
inline std::vector<std::uint32_t> convolve_mod(
    const std::vector<std::uint32_t>& first, const std::vector<std::uint32_t>& second,
    std::uint32_t modulus = 998244353) {
    if (modulus == 0) {
        throw std::invalid_argument("convolution modulus must be positive");
    }
    if (first.empty() || second.empty()) {
        return {};
    }
    if (second.size() > detail::ntt_max_length ||
        first.size() > detail::ntt_max_length - (second.size() - 1)) {
        throw std::length_error("modular convolution output exceeds 2^23 coefficients");
    }
    const auto output_size = first.size() + second.size() - 1;
    if (modulus == 1) {
        return std::vector<std::uint32_t>(output_size);
    }
    if (std::min(first.size(), second.size()) <= 16) {
        const auto& shorter = first.size() <= second.size() ? first : second;
        const auto& longer = first.size() <= second.size() ? second : first;
        std::vector<std::uint32_t> result(output_size);
        for (std::size_t i = 0; i < shorter.size(); ++i) {
            const auto coefficient = static_cast<std::uint64_t>(shorter[i] % modulus);
            for (std::size_t j = 0; j < longer.size(); ++j) {
                result[i + j] = static_cast<std::uint32_t>(
                    (result[i + j] + coefficient * (longer[j] % modulus)) % modulus);
            }
        }
        return result;
    }

    std::size_t padded = 1;
    while (padded < output_size) {
        padded *= 2;
    }
    using namespace detail;
    if (modulus == ntt_prime_a) {
        return convolve_ntt_prime<ntt_prime_a>(first, second, modulus, padded, output_size);
    }
    if (modulus == ntt_prime_b) {
        return convolve_ntt_prime<ntt_prime_b>(first, second, modulus, padded, output_size);
    }
    if (modulus == ntt_prime_c) {
        return convolve_ntt_prime<ntt_prime_c>(first, second, modulus, padded, output_size);
    }

    // At most 2^22 products contribute to any coefficient. With 32-bit input
    // residues each coefficient is below 2^86, and a*b*c is above 2^88.
    auto result = convolve_ntt_prime<ntt_prime_a>(first, second, modulus, padded, output_size);
    const auto second_residues = convolve_ntt_prime<ntt_prime_b>(first, second, modulus, padded, output_size);
    const auto third_residues = convolve_ntt_prime<ntt_prime_c>(first, second, modulus, padded, output_size);
    combine_ntt_residues(result, second_residues, third_residues, modulus);
    return result;
}

// Exact nonnegative convolution. Every coefficient must be below
// 998244353 * 469762049, and the usual output-length bound applies.
inline std::vector<std::uint64_t> convolve_bounded_nonnegative(
    const std::vector<std::uint32_t>& first, const std::vector<std::uint32_t>& second) {
    if (first.empty() || second.empty()) return {};
    constexpr auto a = detail::ntt_prime_a, b = detail::ntt_prime_b;
    const auto first_residues = convolve_mod(first, second, a);
    const auto maximum_first = *std::max_element(first.begin(), first.end());
    const auto maximum_second = *std::max_element(second.begin(), second.end());
    const auto product = std::uint64_t{maximum_first} * maximum_second;
    if (product == 0 || product <= (a - 1) / std::min(first.size(), second.size())) {
        return {first_residues.begin(), first_residues.end()};
    }
    const auto second_residues = convolve_mod(first, second, b);
    constexpr auto inverse_a = modular_power<b>(a % b, b - 2);
    std::vector<std::uint64_t> exact(first_residues.size());
    for (std::size_t i = 0; i < exact.size(); ++i) {
        const auto digit = detail::ntt_multiply<b>(
            (second_residues[i] + b - first_residues[i] % b) % b, inverse_a);
        exact[i] = first_residues[i] + std::uint64_t{a} * digit;
    }
    return exact;
}

}  // namespace cp
#endif

// SPDX-License-Identifier: MIT
#ifndef CP_POLYNOMIAL_SUMMATION_HPP
#define CP_POLYNOMIAL_SUMMATION_HPP

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

#include "mathematics/prime_binomial.hpp"
#include "numerical-algorithms/formal_power_series.hpp"

namespace cp {
namespace detail {

inline std::vector<std::uint32_t> bernoulli_series(const PrimeBinomial& factorials, std::size_t count) {
    std::vector<std::uint32_t> denominator(count);
    for (std::size_t i = 0; i < count; ++i) denominator[i] = factorials.inverse_factorial(i + 1);
    return invert_formal_power_series(denominator, count);
}

}  // namespace detail

// Return B[0] through B[count-1] modulo 998244353, with B[1] = -1/2.
inline std::vector<std::uint32_t> bernoulli_numbers(std::size_t count) {
    constexpr auto mod = detail::ntt_prime_a;
    if (count > detail::ntt_max_length / 2) throw std::length_error("too many Bernoulli numbers");
    const PrimeBinomial factorials(mod, count);
    auto result = detail::bernoulli_series(factorials, count);
    for (std::size_t i = 0; i < count; ++i) result[i] = detail::fps_multiply(result[i], factorials.factorial(i));
    return result;
}

// Given f, return g with g(0) = 0 and g(x+1) - g(x) = f(x).
inline std::vector<std::uint32_t> polynomial_prefix_sum(const std::vector<std::uint32_t>& coefficients) {
    constexpr auto mod = detail::ntt_prime_a;
    const auto n = coefficients.size();
    if (n > detail::ntt_max_length / 2) throw std::length_error("polynomial summation exceeds 2^22 coefficients");
    if (n == 0) return {0};
    const PrimeBinomial factorials(mod, n);
    std::vector<std::uint32_t> weighted(n);
    for (std::size_t i = 0; i < n; ++i) {
        weighted[n - 1 - i] = detail::fps_multiply(coefficients[i] % mod, factorials.factorial(i));
    }
    const auto product = convolve_mod(weighted, detail::bernoulli_series(factorials, n));
    std::vector<std::uint32_t> result(n + 1);
    // The Bernoulli series converts the forward difference into a derivative.
    for (std::size_t i = 0; i < n; ++i) {
        result[i + 1] = detail::fps_multiply(product[n - 1 - i], factorials.inverse_factorial(i + 1));
    }
    return result;
}

}  // namespace cp
#endif

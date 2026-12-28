// SPDX-License-Identifier: MIT
#ifndef CP_POLYNOMIAL_ARITHMETIC_HPP
#define CP_POLYNOMIAL_ARITHMETIC_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

#include "numerical-algorithms/formal_power_series.hpp"
#include "numerical-algorithms/modular_convolution.hpp"

namespace cp {
namespace detail {

inline void normalize_polynomial(std::vector<std::uint32_t>& coefficients) {
    for (auto& coefficient : coefficients) {
        coefficient %= ntt_prime_a;
    }
    while (!coefficients.empty() && coefficients.back() == 0) {
        coefficients.pop_back();
    }
}

}  // namespace detail

// Return the coefficients of f(x+shift), preserving the input length.
inline std::vector<std::uint32_t> polynomial_taylor_shift(
    const std::vector<std::uint32_t>& f, std::uint32_t shift) {
    constexpr auto modulus = detail::ntt_prime_a;
    const auto count = f.size();
    if (count > detail::ntt_max_length / 2) {
        throw std::length_error("polynomial Taylor shift exceeds 2^22 coefficients");
    }
    if (f.empty()) {
        return {};
    }
    std::vector<std::uint32_t> factorial(count, 1), inverse_factorial(count);
    for (std::size_t i = 1; i < count; ++i) {
        factorial[i] = detail::fps_multiply(factorial[i - 1], static_cast<std::uint32_t>(i));
    }
    inverse_factorial.back() = modular_power<modulus>(factorial.back(), modulus - 2);
    for (std::size_t i = count - 1; i > 0; --i) {
        inverse_factorial[i - 1] = detail::fps_multiply(inverse_factorial[i], static_cast<std::uint32_t>(i));
    }

    std::vector<std::uint32_t> reversed(count), powers(count);
    std::uint32_t power = 1;
    shift %= modulus;
    for (std::size_t i = 0; i < count; ++i) {
        reversed[count - i - 1] = detail::fps_multiply(f[i] % modulus, factorial[i]);
        powers[i] = detail::fps_multiply(power, inverse_factorial[i]);
        power = detail::fps_multiply(power, shift);
    }
    const auto product = convolve_mod(reversed, powers);
    for (std::size_t i = 0; i < count; ++i) {
        reversed[i] = detail::fps_multiply(product[count - i - 1], inverse_factorial[i]);
    }
    return reversed;
}

// Return the quotient and remainder in ascending degree order, trimmed of trailing zeros.
inline std::pair<std::vector<std::uint32_t>, std::vector<std::uint32_t>> polynomial_divmod(
    std::vector<std::uint32_t> numerator, std::vector<std::uint32_t> denominator) {
    constexpr auto modulus = detail::ntt_prime_a;
    detail::normalize_polynomial(numerator);
    detail::normalize_polynomial(denominator);
    if (denominator.empty()) {
        throw std::invalid_argument("division by zero polynomial");
    }
    if (numerator.size() < denominator.size()) {
        return {{}, std::move(numerator)};
    }
    if (numerator.size() > detail::ntt_max_length / 2) {
        throw std::length_error("polynomial division exceeds 2^22 coefficients");
    }

    const auto quotient_count = numerator.size() - denominator.size() + 1;
    const std::vector<std::uint32_t> reversed_numerator(numerator.rbegin(),
                                                         numerator.rbegin() + quotient_count);
    const std::vector<std::uint32_t> reversed_denominator(
        denominator.rbegin(), denominator.rbegin() + std::min(denominator.size(), quotient_count));
    auto quotient = convolve_mod(reversed_numerator,
                                 invert_formal_power_series(reversed_denominator, quotient_count));
    quotient.resize(quotient_count);
    std::reverse(quotient.begin(), quotient.end());

    const auto product = convolve_mod(quotient, denominator);
    numerator.resize(denominator.size() - 1);
    for (std::size_t i = 0; i < numerator.size(); ++i) {
        numerator[i] = (numerator[i] + modulus - product[i]) % modulus;
    }
    detail::normalize_polynomial(numerator);
    return {std::move(quotient), std::move(numerator)};
}

}  // namespace cp
#endif

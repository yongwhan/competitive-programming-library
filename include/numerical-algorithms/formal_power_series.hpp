// SPDX-License-Identifier: MIT
#ifndef CP_FORMAL_POWER_SERIES_HPP
#define CP_FORMAL_POWER_SERIES_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <vector>

#include "mathematics/modular_power.hpp"
#include "numerical-algorithms/modular_convolution.hpp"

namespace cp {

// Return the first count coefficients of 1/f over F_998244353.
inline std::vector<std::uint32_t> invert_formal_power_series(
    const std::vector<std::uint32_t>& f, std::size_t count) {
    constexpr auto modulus = detail::ntt_prime_a;
    if (count == 0) {
        return {};
    }
    if (f.empty() || f.front() % modulus == 0) {
        throw std::invalid_argument("series constant coefficient must be nonzero modulo 998244353");
    }
    if (count > detail::ntt_max_length / 2) {
        throw std::length_error("series inverse exceeds 2^22 coefficients");
    }

    std::vector<std::uint32_t> inverse{modular_power<modulus>(f.front() % modulus, modulus - 2)};
    while (inverse.size() < count) {
        const auto known = inverse.size();
        const auto target = std::min(2 * known, count);
        const std::vector<std::uint32_t> prefix(f.begin(), f.begin() + std::min(f.size(), target));
        auto product = convolve_mod(prefix, inverse, modulus);
        product.resize(target);
        // f*g = 1 + x^known * error (mod x^target). Subtract x^known * g*error.
        const std::vector<std::uint32_t> error(product.begin() + known, product.end());
        const auto correction = convolve_mod(inverse, error, modulus);
        for (std::size_t i = 0; i < target - known; ++i) {
            inverse.push_back(correction[i] == 0 ? 0 : modulus - correction[i]);
        }
    }
    return inverse;
}

namespace detail {

inline std::uint32_t fps_multiply(std::uint32_t a, std::uint32_t b) {
    return static_cast<std::uint64_t>(a) * b % ntt_prime_a;
}

}  // namespace detail

// Return the first count coefficients of log(f), for f(0) = 1.
inline std::vector<std::uint32_t> log_formal_power_series(
    const std::vector<std::uint32_t>& f, std::size_t count) {
    constexpr auto modulus = detail::ntt_prime_a;
    if (count == 0) {
        return {};
    }
    if (f.empty() || f.front() % modulus != 1) {
        throw std::invalid_argument("series logarithm requires constant coefficient one");
    }
    if (count > detail::ntt_max_length / 2) {
        throw std::length_error("series logarithm exceeds 2^22 coefficients");
    }
    std::vector<std::uint32_t> result(count);
    if (f.size() <= 1 || count == 1) {
        return result;
    }
    std::vector<std::uint32_t> derivative(std::min(f.size(), count) - 1);
    for (std::size_t i = 1; i <= derivative.size(); ++i) {
        derivative[i - 1] = static_cast<std::uint64_t>(f[i]) * i % modulus;
    }
    // (log f)' = f'/f. Integrate using the linear recurrence for field inverses.
    const auto quotient = convolve_mod(derivative, invert_formal_power_series(f, count - 1), modulus);
    std::vector<std::uint32_t> inverse(count);
    inverse[1] = 1;
    for (std::size_t i = 1; i < count; ++i) {
        if (i > 1) {
            inverse[i] = modulus - detail::fps_multiply(
                static_cast<std::uint32_t>(modulus / i), inverse[modulus % i]);
        }
        result[i] = detail::fps_multiply(quotient[i - 1], inverse[i]);
    }
    return result;
}

// Return the first count coefficients of exp(f), for f(0) = 0.
inline std::vector<std::uint32_t> exp_formal_power_series(
    const std::vector<std::uint32_t>& f, std::size_t count) {
    constexpr auto modulus = detail::ntt_prime_a;
    if (count == 0) {
        return {};
    }
    if (!f.empty() && f.front() % modulus != 0) {
        throw std::invalid_argument("series exponential requires constant coefficient zero");
    }
    if (count > detail::ntt_max_length / 2) {
        throw std::length_error("series exponential exceeds 2^22 coefficients");
    }
    std::vector<std::uint32_t> result{1};
    if (f.size() <= 1) {
        result.resize(count);
        return result;
    }
    result.reserve(count);
    while (result.size() < count) {
        const auto known = result.size();
        const auto target = std::min(2 * known, count);
        const auto log = log_formal_power_series(result, target);
        // exp(f) = result * exp(f-log(result)). The residual starts at x^known,
        // so only its linear term contributes below x^target.
        std::vector<std::uint32_t> residual(target - known);
        for (std::size_t i = known; i < target; ++i) {
            const auto coefficient = i < f.size() ? f[i] % modulus : 0;
            residual[i - known] = (coefficient + modulus - log[i]) % modulus;
        }
        const auto correction = convolve_mod(result, residual, modulus);
        result.insert(result.end(), correction.begin(), correction.begin() + residual.size());
    }
    return result;
}

// Return the first count coefficients of f^exponent for a nonnegative exponent.
inline std::vector<std::uint32_t> pow_formal_power_series(
    const std::vector<std::uint32_t>& f, std::uint64_t exponent, std::size_t count) {
    constexpr auto modulus = detail::ntt_prime_a;
    if (count == 0) {
        return {};
    }
    if (count > detail::ntt_max_length / 2) {
        throw std::length_error("series power exceeds 2^22 coefficients");
    }
    if (exponent == 0) {
        std::vector<std::uint32_t> result(count);
        result[0] = 1;
        return result;
    }
    const auto limit = std::min(f.size(), count);
    std::size_t first = 0;
    while (first < limit && f[first] % modulus == 0) {
        ++first;
    }
    if (first == limit || first > (count - 1) / exponent) {
        return std::vector<std::uint32_t>(count);
    }
    const auto shift = static_cast<std::size_t>(first * exponent);
    const auto leading = f[first] % modulus;
    const auto inverse = modular_power<modulus>(leading, modulus - 2);
    std::vector<std::uint32_t> normalized(std::min(f.size() - first, count - shift));
    for (std::size_t i = 0; i < normalized.size(); ++i) {
        normalized[i] = detail::fps_multiply(f[first + i] % modulus, inverse);
    }
    auto log = log_formal_power_series(normalized, count - shift);
    for (auto& term : log) {
        term = detail::fps_multiply(term, static_cast<std::uint32_t>(exponent % modulus));
    }
    auto power = exp_formal_power_series(log, count - shift);
    const auto scale = modular_power<modulus>(leading, exponent % (modulus - 1));
    for (auto& term : power) {
        term = detail::fps_multiply(term, scale);
    }
    power.insert(power.begin(), shift, 0);
    return power;
}

namespace detail {

// Tonelli–Shanks in the fixed NTT field: p-1 = 119 * 2^23 and 3 is primitive.
inline std::optional<std::uint32_t> fps_leading_square_root(std::uint32_t value) {
    constexpr auto mod = ntt_prime_a;
    if (modular_power<mod>(value, (mod - 1) / 2) != 1) {
        return std::nullopt;
    }
    auto root = modular_power<mod>(value, 60);
    auto remainder = modular_power<mod>(value, 119);
    auto generator = modular_power<mod>(3, 119);
    int order = 23;
    while (remainder != 1) {
        int exponent = 0;
        for (auto square = remainder; square != 1; square = fps_multiply(square, square)) {
            ++exponent;
        }
        auto correction = generator;
        for (int i = 0; i < order - exponent - 1; ++i) {
            correction = fps_multiply(correction, correction);
        }
        generator = fps_multiply(correction, correction);
        remainder = fps_multiply(remainder, generator);
        root = fps_multiply(root, correction);
        order = exponent;
    }
    return std::min(root, mod - root);
}

}  // namespace detail

// Return a root modulo x^count, or nullopt if it does not exist.
inline std::optional<std::vector<std::uint32_t>> sqrt_formal_power_series(
    const std::vector<std::uint32_t>& f, std::size_t count) {
    constexpr auto modulus = detail::ntt_prime_a;
    if (count > detail::ntt_max_length / 2) {
        throw std::length_error("series square root exceeds 2^22 coefficients");
    }
    const auto limit = std::min(f.size(), count);
    std::size_t first = 0;
    while (first < limit && f[first] % modulus == 0) {
        ++first;
    }
    if (first == limit) {
        return std::vector<std::uint32_t>(count);
    }
    if (first % 2 != 0) {
        return std::nullopt;
    }
    const auto leading = f[first] % modulus;
    const auto root = detail::fps_leading_square_root(leading);
    if (!root) {
        return std::nullopt;
    }

    const auto inverse = modular_power<modulus>(leading, modulus - 2);
    std::vector<std::uint32_t> normalized(limit - first);
    for (std::size_t i = 0; i < normalized.size(); ++i) {
        normalized[i] = detail::fps_multiply(f[first + i] % modulus, inverse);
    }
    auto logarithm = log_formal_power_series(normalized, count - first);
    for (auto& coefficient : logarithm) {
        coefficient = detail::fps_multiply(coefficient, (modulus + 1) / 2);
    }
    auto answer = exp_formal_power_series(logarithm, count - first);
    for (auto& coefficient : answer) {
        coefficient = detail::fps_multiply(coefficient, *root);
    }
    // Coefficients at and above count-first/2 do not affect the requested square.
    answer.insert(answer.begin(), first / 2, 0);
    answer.resize(count);
    return answer;
}

}  // namespace cp
#endif

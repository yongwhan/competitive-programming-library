// SPDX-License-Identifier: MIT
#ifndef CP_SPARSE_FORMAL_POWER_SERIES_HPP
#define CP_SPARSE_FORMAL_POWER_SERIES_HPP

#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

#include "numerical-algorithms/formal_power_series.hpp"

namespace cp {

using SparseSeries = std::vector<std::pair<std::size_t, std::uint32_t>>;

namespace detail {
namespace sparse_fps {

constexpr auto modulus = ntt_prime_a;

inline SparseSeries normalize(const SparseSeries& series, std::size_t count) {
    if (count > modulus) {
        throw std::length_error("sparse series truncation exceeds the field characteristic");
    }
    SparseSeries terms;
    for (std::size_t i = 0; i < series.size(); ++i) {
        const auto [degree, coefficient] = series[i];
        if (i > 0 && degree <= series[i - 1].first) {
            throw std::invalid_argument("sparse series degrees must be strictly increasing");
        }
        if (degree < count && coefficient % modulus != 0) {
            terms.emplace_back(degree, coefficient % modulus);
        }
    }
    return terms;
}

inline std::uint32_t constant(const SparseSeries& series) {
    return !series.empty() && series.front().first == 0 ? series.front().second : 0;
}

inline std::vector<std::uint32_t> reciprocal(const SparseSeries& series, std::size_t count) {
    std::vector<std::uint32_t> result(count);
    const auto inverse = modular_power<modulus>(series.front().second, modulus - 2);
    result[0] = inverse;
    for (std::size_t i = 1; i < count; ++i) {
        std::uint32_t sum = 0;
        for (std::size_t k = 1; k < series.size() && series[k].first <= i; ++k) {
            const auto [degree, coefficient] = series[k];
            sum = (sum + fps_multiply(coefficient, result[i - degree])) % modulus;
        }
        result[i] = sum == 0 ? 0 : fps_multiply(modulus - sum, inverse);
    }
    return result;
}

inline std::vector<std::uint32_t> inverse_degrees(std::size_t count) {
    std::vector<std::uint32_t> inverses(count, 1);
    for (std::size_t i = 2; i < count; ++i) {
        inverses[i] = modulus - fps_multiply(modulus / i, inverses[modulus % i]);
    }
    return inverses;
}

inline void scale_nonconstant_terms_by_degree(SparseSeries& terms) {
    for (auto& [degree, coefficient] : terms) {
        coefficient = fps_multiply(static_cast<std::uint32_t>(degree), coefficient);
    }
}

// Solve f g' = alpha f' g after removing the leading monomial of f.
inline std::vector<std::uint32_t> power_with_constant(
    const SparseSeries& series, std::uint32_t alpha, std::uint32_t constant_term,
    std::size_t count) {
    struct Weight {
        std::size_t degree;
        std::uint32_t coefficient, derivative;
    };
    const auto valuation = series.front().first;
    const auto inverse = modular_power<modulus>(series.front().second, modulus - 2);
    std::vector<Weight> weights;
    for (std::size_t i = 1; i < series.size(); ++i) {
        const auto degree = series[i].first - valuation;
        if (degree >= count) break;
        const auto coefficient = fps_multiply(series[i].second, inverse);
        const auto derivative = fps_multiply((alpha + 1) % modulus, degree);
        weights.push_back({degree, coefficient, fps_multiply(coefficient, derivative)});
    }

    std::vector<std::uint32_t> result(count);
    result[0] = constant_term;
    if (weights.empty()) return result;
    const auto inverses = inverse_degrees(count);
    for (std::size_t i = 1; i < count; ++i) {
        std::uint32_t sum = 0;
        for (const auto& [degree, coefficient, derivative] : weights) {
            if (degree > i) break;
            // i*g[i] = sum(((alpha + 1)*degree - i) * f[degree] * g[i-degree]).
            const auto weight = (derivative + modulus - fps_multiply(i, coefficient)) % modulus;
            sum = (sum + fps_multiply(weight, result[i - degree])) % modulus;
        }
        result[i] = fps_multiply(sum, inverses[i]);
    }
    return result;
}

}  // namespace sparse_fps
}  // namespace detail

// Sparse terms have strictly increasing degrees; missing coefficients are zero.
inline std::vector<std::uint32_t> invert_sparse_formal_power_series(
    const SparseSeries& series, std::size_t count) {
    if (count == 0) return {};
    auto terms = detail::sparse_fps::normalize(series, count);
    if (detail::sparse_fps::constant(terms) == 0) {
        throw std::invalid_argument("sparse series inverse requires a nonzero constant");
    }
    return detail::sparse_fps::reciprocal(terms, count);
}

inline std::vector<std::uint32_t> log_sparse_formal_power_series(
    const SparseSeries& series, std::size_t count) {
    if (count == 0) return {};
    auto terms = detail::sparse_fps::normalize(series, count);
    if (detail::sparse_fps::constant(terms) != 1) {
        throw std::invalid_argument("sparse series logarithm requires constant coefficient one");
    }
    std::vector<std::uint32_t> result(count);
    if (terms.size() == 1) return result;
    constexpr auto modulus = detail::sparse_fps::modulus;
    const auto reciprocal = detail::sparse_fps::reciprocal(terms, count - 1);
    const auto inverses = detail::sparse_fps::inverse_degrees(count);
    terms.erase(terms.begin());
    detail::sparse_fps::scale_nonconstant_terms_by_degree(terms);
    // (log f)' = f'/f. Keep the derivative coefficients indexed by their original degrees.
    for (std::size_t i = 1; i < count; ++i) {
        std::uint32_t sum = 0;
        for (const auto& [degree, coefficient] : terms) {
            if (degree > i) break;
            sum = (sum + detail::fps_multiply(coefficient, reciprocal[i - degree])) % modulus;
        }
        result[i] = detail::fps_multiply(sum, inverses[i]);
    }
    return result;
}

inline std::vector<std::uint32_t> exp_sparse_formal_power_series(
    const SparseSeries& series, std::size_t count) {
    if (count == 0) return {};
    auto terms = detail::sparse_fps::normalize(series, count);
    if (detail::sparse_fps::constant(terms) != 0) {
        throw std::invalid_argument("sparse series exponential requires constant coefficient zero");
    }
    std::vector<std::uint32_t> result(count);
    result[0] = 1;
    if (terms.empty()) return result;
    constexpr auto modulus = detail::sparse_fps::modulus;
    const auto inverses = detail::sparse_fps::inverse_degrees(count);
    detail::sparse_fps::scale_nonconstant_terms_by_degree(terms);
    // If g = exp(f), the coefficient of degree i - 1 in g' = f'g determines g[i].
    for (std::size_t i = 1; i < count; ++i) {
        std::uint32_t sum = 0;
        for (const auto& [degree, coefficient] : terms) {
            if (degree > i) break;
            sum = (sum + detail::fps_multiply(coefficient, result[i - degree])) % modulus;
        }
        result[i] = detail::fps_multiply(sum, inverses[i]);
    }
    return result;
}

// Return the first count coefficients of f^exponent. An exponent of zero gives one.
inline std::vector<std::uint32_t> pow_sparse_formal_power_series(
    const SparseSeries& series, std::uint64_t exponent, std::size_t count) {
    if (count == 0) return {};
    const auto terms = detail::sparse_fps::normalize(series, count);
    if (exponent == 0) {
        std::vector<std::uint32_t> result(count);
        result[0] = 1;
        return result;
    }
    if (terms.empty() || terms.front().first > (count - 1) / exponent) {
        return std::vector<std::uint32_t>(count);
    }
    constexpr auto modulus = detail::sparse_fps::modulus;
    const auto shift = static_cast<std::size_t>(terms.front().first * exponent);
    auto result = detail::sparse_fps::power_with_constant(
        terms, exponent % modulus, modular_power<modulus>(terms.front().second, exponent), count - shift);
    result.insert(result.begin(), shift, 0);
    return result;
}

// Return one square root modulo x^count, or nullopt if it does not exist.
inline std::optional<std::vector<std::uint32_t>> sqrt_sparse_formal_power_series(
    const SparseSeries& series, std::size_t count) {
    if (count == 0) return std::vector<std::uint32_t>{};
    const auto terms = detail::sparse_fps::normalize(series, count);
    if (terms.empty()) return std::vector<std::uint32_t>(count);
    const auto [valuation, leading] = terms.front();
    if (valuation % 2 != 0) return std::nullopt;
    const auto root = detail::fps_leading_square_root(leading);
    if (!root) return std::nullopt;
    constexpr auto modulus = detail::sparse_fps::modulus;
    auto result = detail::sparse_fps::power_with_constant(
        terms, (modulus + 1) / 2, *root, count - valuation);
    result.insert(result.begin(), valuation / 2, 0);
    result.resize(count);
    return result;
}

}  // namespace cp
#endif

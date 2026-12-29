// SPDX-License-Identifier: MIT
#ifndef CP_SPARSE_FORMAL_POWER_SERIES_HPP
#define CP_SPARSE_FORMAL_POWER_SERIES_HPP

#include <cstddef>
#include <cstdint>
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

}  // namespace cp
#endif

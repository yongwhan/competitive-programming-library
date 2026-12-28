// SPDX-License-Identifier: MIT
#ifndef CP_FORMAL_SERIES_COMPOSITION_HPP
#define CP_FORMAL_SERIES_COMPOSITION_HPP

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

using PackedSeries = std::vector<std::uint32_t>;
inline constexpr std::size_t composition_max_count = std::size_t{1} << 19;

inline std::size_t composition_width(std::size_t count) {
    if (count > composition_max_count) {
        throw std::length_error("formal series composition exceeds 2^19 coefficients");
    }
    std::size_t width = 1;
    while (width < count) {
        width *= 2;
    }
    return width;
}

// Rows hold increasing powers of x for each y exponent. A row has width
// 2*n so a product of two x polynomials of degree < n cannot enter the next row.
inline PackedSeries composition_denominator(const PackedSeries& inner, std::size_t n,
                                             std::size_t count) {
    PackedSeries denominator(2 * n + std::min(inner.size(), count));
    denominator[0] = 1;
    for (std::size_t i = 1; i < std::min(inner.size(), count); ++i) {
        denominator[2 * n + i] = (ntt_prime_a - inner[i] % ntt_prime_a) % ntt_prime_a;
    }
    return denominator;
}

inline PackedSeries reflect_series_x(PackedSeries packed) {
    for (std::size_t i = 1; i < packed.size(); i += 2) {
        if (packed[i] != 0) {
            packed[i] = ntt_prime_a - packed[i];
        }
    }
    return packed;
}

inline void trim_packed_series(PackedSeries& packed) {
    while (!packed.empty() && packed.back() == 0) {
        packed.pop_back();
    }
}

// Keep one x parity and halve the row stride, retaining at most rows y terms.
inline PackedSeries halve_series_x(const PackedSeries& product, std::size_t width, std::size_t rows,
                                   std::size_t parity) {
    PackedSeries result((rows - 1) * width + width / 2);
    for (std::size_t row = 0; row < rows; ++row) {
        for (std::size_t x = 0; x < width / 2; ++x) {
            const auto index = 2 * (row * width + x) + parity;
            if (index < product.size()) {
                result[row * width + x] = product[index];
            }
        }
    }
    trim_packed_series(result);
    return result;
}

// Kinoshita–Li coefficient windows. Return y degrees [first, reversed.size())
// of reversed(y)/denominator(x,y), modulo x^width, with y renumbered from zero.
inline PackedSeries compose_series_window(const PackedSeries& reversed, const PackedSeries& denominator,
                                          std::size_t width, std::size_t first) {
    const auto last = reversed.size();
    if (width == 1) {
        // The supplied inner series has constant term zero, so Q(0,y)=1 at every level.
        PackedSeries window(2 * (last - first) - 1);
        for (std::size_t y = first; y < last; ++y) {
            window[2 * (y - first)] = reversed[y];
        }
        return window;
    }
    const auto stride = 2 * width;
    const auto degree = (denominator.size() - 1) / stride;
    const auto reflected = reflect_series_x(denominator);
    const auto reduced = halve_series_x(convolve_mod(denominator, reflected), width,
                                        std::min(last, degree * 2 + 1), 0);
    const auto lower = first > degree ? first - degree : 0;
    const auto half = compose_series_window(reversed, reduced, width / 2, lower);
    // Substituting x^2 also doubles the row stride.
    PackedSeries expanded(2 * half.size() - 1);
    for (std::size_t i = 0; i < half.size(); ++i) {
        expanded[2 * i] = half[i];
    }
    trim_packed_series(expanded);
    const auto product = convolve_mod(expanded, reflected);
    PackedSeries window((last - first - 1) * stride + width);
    for (std::size_t y = first; y < last; ++y) {
        const auto start = (y - lower) * stride;
        if (start < product.size()) {
            const auto copied = std::min(width, product.size() - start);
            std::copy_n(product.begin() + start, copied, window.begin() + (y - first) * stride);
        }
    }
    return window;
}

// Compute [x^index]f(x)^j for 0 <= j <= index using the same even/odd reduction.
inline PackedSeries project_series_coefficient(const PackedSeries& f, std::size_t index,
                                               std::size_t width) {
    const auto limit = index + 1;
    auto denominator = composition_denominator(f, width, limit);
    PackedSeries numerator{1};
    while (width > 1) {
        const auto stride = 2 * width;
        const auto degree = (denominator.size() - 1) / stride;
        const auto reflected = reflect_series_x(denominator);
        const auto rows = std::min(limit, (numerator.size() - 1) / stride + degree + 1);
        numerator = halve_series_x(convolve_mod(numerator, reflected), width, rows, index % 2);
        // The linear term of f is nonzero, so the projection of f^original_index
        // is nonzero. A zero numerator here would contradict that invariant.
        denominator = halve_series_x(convolve_mod(denominator, reflected), width,
                                     std::min(limit, degree * 2 + 1), 0);
        width /= 2;
        index /= 2;
    }
    PackedSeries values(limit);
    for (std::size_t i = 0; i < numerator.size(); i += 2) {
        values[i / 2] = numerator[i];
    }
    return values;
}

}  // namespace detail

// Return the first count coefficients of outer(inner(x)), with inner(0)=0.
inline std::vector<std::uint32_t> compose_formal_power_series(
    const std::vector<std::uint32_t>& outer, const std::vector<std::uint32_t>& inner,
    std::size_t count) {
    if (count == 0) {
        return {};
    }
    const auto width = detail::composition_width(count);
    if (!inner.empty() && inner.front() % detail::ntt_prime_a != 0) {
        throw std::invalid_argument("formal series composition requires inner constant zero");
    }

    const auto terms = std::min(outer.size(), count);
    detail::PackedSeries reversed;
    reversed.reserve(terms);
    for (auto i = terms; i > 0; --i) {
        reversed.push_back(outer[i - 1] % detail::ntt_prime_a);
    }
    const auto first = std::find_if(reversed.begin(), reversed.end(), [](auto term) { return term != 0; });
    reversed.erase(reversed.begin(), first);
    if (reversed.size() <= 1 || inner.size() <= 1) {
        std::vector<std::uint32_t> result(count);
        if (!reversed.empty()) {
            result[0] = reversed.back();
        }
        return result;
    }
    auto denominator = detail::composition_denominator(inner, width, count);
    detail::trim_packed_series(denominator);
    auto result = detail::compose_series_window(reversed, denominator, width, reversed.size() - 1);
    result.resize(count);
    return result;
}

// Return the inverse under composition, so f(result(x)) = x modulo x^count.
inline std::vector<std::uint32_t> revert_formal_power_series(
    const std::vector<std::uint32_t>& f, std::size_t count) {
    constexpr auto mod = detail::ntt_prime_a;
    if (count == 0) {
        return {};
    }
    const auto width = detail::composition_width(count);
    if (f.size() < 2 || f.front() % mod != 0 || f[1] % mod == 0) {
        throw std::invalid_argument("series reversion requires constant zero and nonzero linear term");
    }
    if (count == 1) {
        return {0};
    }
    const auto degree = count - 1;
    const auto projected = detail::project_series_coefficient(f, degree, width);
    const auto inverse_linear = modular_power<mod>(f[1], mod - 2);
    const auto inverse_leading = modular_power<mod>(inverse_linear, degree);
    const auto inverse_degree = modular_power<mod>(degree, mod - 2);
    std::vector<std::uint32_t> log_input(degree);
    std::vector<std::uint32_t> inverses(degree + 1);
    inverses[1] = 1;
    for (std::size_t j = 1; j <= degree; ++j) {
        if (j > 1) {
            inverses[j] = mod - detail::fps_multiply(static_cast<std::uint32_t>(mod / j), inverses[mod % j]);
        }
        // Lagrange inversion gives [x^(degree-j)](f_inverse(x)/x)^(-degree).
        log_input[degree - j] = detail::fps_multiply(
            detail::fps_multiply(projected[j], inverse_leading),
            detail::fps_multiply(static_cast<std::uint32_t>(degree), inverses[j]));
    }
    auto logarithm = log_formal_power_series(log_input, degree);
    for (auto& coefficient : logarithm) {
        coefficient = detail::fps_multiply(coefficient, mod - inverse_degree);
    }
    auto result = exp_formal_power_series(logarithm, degree);
    for (auto& coefficient : result) {
        coefficient = detail::fps_multiply(coefficient, inverse_linear);
    }
    result.insert(result.begin(), 0);
    return result;
}

}  // namespace cp
#endif

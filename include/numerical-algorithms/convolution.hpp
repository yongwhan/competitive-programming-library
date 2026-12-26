// SPDX-License-Identifier: MIT

#ifndef CP_CONVOLUTION_HPP
#define CP_CONVOLUTION_HPP

#include <algorithm>
#include <cmath>
#include <complex>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace cp {
namespace detail {

inline void transform(std::vector<std::complex<double>>& values, bool inverse) {
    const auto size = values.size();
    for (std::size_t i = 1, reversed = 0; i < size; ++i) {
        auto bit = size / 2;
        while ((reversed & bit) != 0) {
            reversed ^= bit;
            bit /= 2;
        }
        reversed ^= bit;
        if (i < reversed) {
            std::swap(values[i], values[reversed]);
        }
    }

    for (std::size_t half = 1; half < size; half *= 2) {
        const double angle = (inverse ? 1 : -1) * std::acos(-1.0) / static_cast<double>(half);
        for (std::size_t offset = 0; offset < half; ++offset) {
            const auto phase = std::polar(1.0, angle * static_cast<double>(offset));
            for (std::size_t i = offset; i < size; i += 2 * half) {
                const auto even = values[i];
                const auto odd = values[i + half] * phase;
                values[i] = even + odd;
                values[i + half] = even - odd;
            }
        }
    }

    if (inverse) {
        for (auto& value : values) {
            value /= static_cast<double>(size);
        }
    }
}

}  // namespace detail

// Approximate real convolution. Large input magnitudes can amplify rounding error.
inline std::vector<double> convolve(const std::vector<double>& first, const std::vector<double>& second) {
    if (first.empty() || second.empty()) {
        return {};
    }
    const auto maximum = std::numeric_limits<std::size_t>::max();
    if (first.size() > maximum - (second.size() - 1)) {
        throw std::length_error("Convolution output length overflows size_t");
    }
    const auto output_size = first.size() + (second.size() - 1);
    std::size_t padded = 1;
    while (padded < output_size) {
        if (padded > maximum / 2) {
            throw std::length_error("Convolution transform length overflows size_t");
        }
        padded *= 2;
    }

    std::vector<std::complex<double>> left(padded);
    std::vector<std::complex<double>> right(padded);
    std::copy(first.begin(), first.end(), left.begin());
    std::copy(second.begin(), second.end(), right.begin());
    detail::transform(left, false);
    detail::transform(right, false);
    for (std::size_t i = 0; i < padded; ++i) {
        left[i] *= right[i];
    }
    detail::transform(left, true);

    std::vector<double> result(output_size);
    for (std::size_t i = 0; i < output_size; ++i) {
        result[i] = left[i].real();
    }
    return result;
}

}  // namespace cp

#endif

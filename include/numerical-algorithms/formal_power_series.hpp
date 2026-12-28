// SPDX-License-Identifier: MIT
#ifndef CP_FORMAL_POWER_SERIES_HPP
#define CP_FORMAL_POWER_SERIES_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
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

}  // namespace cp
#endif

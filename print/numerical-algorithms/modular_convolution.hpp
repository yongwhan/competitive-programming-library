// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_MODULAR_CONVOLUTION_HPP
#define CP_PRINT_MODULAR_CONVOLUTION_HPP
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <utility>
#include "numerical-algorithms/convolution_998244353.hpp"

namespace cp {
namespace detail {
constexpr std::uint32_t ntt_prime_a = 998244353;
constexpr std::size_t ntt_max_length = std::size_t{1} << 23;
} // namespace detail

inline Coefficients convolve_mod(Coefficients a, Coefficients b,
                                std::uint32_t modulus = detail::ntt_prime_a) {
    assert(modulus == detail::ntt_prime_a);
    (void)modulus;
    return convolution_998244353(std::move(a),std::move(b));
}
} // namespace cp
#endif

// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_MODULAR_CONVOLUTION_HPP
#define CP_PRINT_MODULAR_CONVOLUTION_HPP
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace cp {
namespace detail {
constexpr std::uint32_t ntt_prime_a = 998244353;
constexpr std::size_t ntt_max_length = std::size_t{1} << 23;

template<std::uint32_t Mod>
std::uint32_t ntt_power(std::uint64_t base, std::uint32_t exponent) {
    std::uint64_t result = 1;
    for (; exponent; exponent >>= 1, base = base * base % Mod) {
        if (exponent & 1) result = result * base % Mod;
    }
    return static_cast<std::uint32_t>(result);
}

inline void print_ntt(std::vector<std::uint32_t>& a,
                      const std::vector<std::uint32_t>& roots) {
    constexpr auto mod = ntt_prime_a;
    auto n = a.size();
    for (std::size_t i = 1, j = 0; i < n; ++i) {
        auto bit = n / 2;
        while (bit & j) { j ^= bit; bit /= 2; }
        j ^= bit;
        if (i < j) std::swap(a[i], a[j]);
    }
    for (std::size_t half = 1; half < n; half *= 2) {
        for (std::size_t l = 0; l < n; l += 2*half) {
            for (std::size_t j = 0; j < half; ++j) {
                auto u = a[l+j];
                auto v = std::uint64_t{roots[half+j]} * a[l+j+half] % mod;
                a[l+j] = u+v < mod ? u+v : u+v-mod;
                a[l+j+half] = u >= v ? u-v : u+mod-v;
            }
        }
    }
}
} // namespace detail

inline std::vector<std::uint32_t> convolve_mod(std::vector<std::uint32_t> a,
    std::vector<std::uint32_t> b, std::uint32_t modulus = detail::ntt_prime_a) {
    constexpr auto mod = detail::ntt_prime_a;
    assert(modulus == mod);
    (void)modulus;
    if (a.empty() || b.empty()) return {};
    auto count = a.size() + b.size() - 1;
    assert(count <= detail::ntt_max_length);
    std::size_t n = 1;
    while (n < count) n *= 2;
    for (auto& x : a) x %= mod;
    for (auto& x : b) x %= mod;
    a.resize(n);
    b.resize(n);
    std::vector<std::uint32_t> roots(n);
    for (std::size_t half = 1; half < n; half *= 2) {
        auto step = detail::ntt_power<mod>(3, (mod-1)/(2*half));
        roots[half] = 1;
        for (std::size_t j = 1; j < half; ++j)
            roots[half+j] = std::uint64_t{roots[half+j-1]} * step % mod;
    }
    detail::print_ntt(a, roots);
    detail::print_ntt(b, roots);
    for (std::size_t i = 0; i < n; ++i) a[i] = std::uint64_t{a[i]} * b[i] % mod;
    // A forward transform with reversed frequency indices gives the inverse.
    std::reverse(a.begin() + 1, a.end());
    detail::print_ntt(a, roots);
    auto scale = detail::ntt_power<mod>(n, mod-2);
    a.resize(count);
    for (auto& x : a) x = std::uint64_t{x} * scale % mod;
    return a;
}
} // namespace cp
#endif

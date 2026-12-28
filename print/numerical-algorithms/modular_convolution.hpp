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
std::uint32_t ntt_power(std::uint64_t a, std::uint32_t e) {
    std::uint64_t r = 1;
    for (; e; e /= 2, a = a*a%Mod) if (e%2) r = r*a%Mod;
    return static_cast<std::uint32_t>(r);
}
} // namespace detail

inline std::vector<std::uint32_t> convolve_mod(std::vector<std::uint32_t> a,
    std::vector<std::uint32_t> b, std::uint32_t modulus = detail::ntt_prime_a) {
    constexpr auto mod = detail::ntt_prime_a;
    assert(modulus == mod);
    (void)modulus;
    if (a.empty() || b.empty()) return {};
    auto count = a.size()+b.size()-1;
    assert(count <= detail::ntt_max_length);
    int n = 1;
    while (static_cast<std::size_t>(n) < count) n *= 2;
    for (auto& x : a) x %= mod;
    for (auto& x : b) x %= mod;
    a.resize(n);
    b.resize(n);

    auto mul = [](auto x, auto y) { return std::uint64_t(x)*y % mod; };
    std::vector<std::uint32_t> roots(n,1);
    for (int k = 1; k < n; k *= 2) {
        auto w = detail::ntt_power<mod>(3,(mod-1)/(2*k));
        for (int j = 1; j < k; ++j) roots[k+j] = mul(roots[k+j-1],w);
    }
    auto transform = [&](auto& values) {
        for (int i = 1, j = 0; i < n; ++i) {
            int bit = n/2;
            for (; j & bit; bit /= 2) j ^= bit;
            j ^= bit;
            if (i < j) std::swap(values[i],values[j]);
        }
        for (int k = 1; k < n; k *= 2) for (int i = 0; i < n; i += 2*k) {
            for (int j = 0; j < k; ++j) {
                auto u = values[i+j], v = static_cast<std::uint32_t>(mul(roots[k+j],values[i+j+k]));
                values[i+j] = u+v < mod ? u+v : u+v-mod;
                values[i+j+k] = u >= v ? u-v : u+mod-v;
            }
        }
    };
    transform(a);
    transform(b);
    for (int i = 0; i < n; ++i) a[i] = mul(a[i],b[i]);
    std::reverse(a.begin()+1,a.end());
    transform(a);
    a.resize(count);
    auto inverse = detail::ntt_power<mod>(n,mod-2);
    for (auto& x : a) x = mul(x,inverse);
    return a;
}
} // namespace cp
#endif

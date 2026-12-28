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
    // Descending stages produce bit-reversed frequencies. Ascending stages
    // consume that same order, so the product needs no permutation.
    auto transform = [&](auto& values, bool ascending) {
        for (int k = ascending ? 1 : n/2; k && k < n; k = ascending ? k*2 : k/2) {
            for (int i = 0; i < n; i += 2*k) for (int j = 0; j < k; ++j) {
                auto& u = values[i+j];
                auto& v = values[i+j+k];
                if (ascending) v = mul(v,roots[k+j]);
                auto sum = u+v, diff = u+mod-v;
                u = sum < mod ? sum : sum-mod;
                v = diff < mod ? diff : diff-mod;
                if (!ascending) v = mul(v,roots[k+j]);
            }
        }
    };
    transform(a,false);
    transform(b,false);
    for (int i = 0; i < n; ++i) a[i] = mul(a[i],b[i]);
    transform(a,true);
    std::reverse(a.begin()+1,a.end());
    a.resize(count);
    auto inverse = detail::ntt_power<mod>(n,mod-2);
    for (auto& x : a) x = mul(x,inverse);
    return a;
}
} // namespace cp
#endif

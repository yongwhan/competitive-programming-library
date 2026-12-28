// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_MODULAR_CONVOLUTION_HPP
#define CP_PRINT_MODULAR_CONVOLUTION_HPP
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace cp {
using Coefficients = std::vector<std::uint32_t>;
using std::size_t;
using std::uint32_t;
using std::uint64_t;
using std::vector;

namespace detail {
constexpr uint32_t ntt_prime_a = 998244353;
constexpr size_t ntt_max_length = size_t{1} << 23;

template<uint32_t Mod>
uint32_t ntt_power(uint64_t a, uint32_t e) {
    uint64_t r = 1;
    for (; e; e /= 2, a = a*a%Mod) if (e%2) r = r*a%Mod;
    return r;
}
} // namespace detail

inline Coefficients convolve_mod(Coefficients a,
    Coefficients b, uint32_t modulus = detail::ntt_prime_a) {
    constexpr auto mod = detail::ntt_prime_a;
    assert(modulus == mod);
    (void)modulus;
    if (a.empty() || b.empty()) return {};
    auto count = a.size()+b.size()-1;
    assert(count <= detail::ntt_max_length);
    size_t n = 1;
    while (n < count) n *= 2;

    auto mul = [](auto x, auto y) { return uint64_t(x)*y % mod; };
    Coefficients roots(n/2,1);
    auto w = detail::ntt_power<mod>(3,(mod-1)/n);
    for (size_t i = 1; i < roots.size(); ++i) roots[i] = mul(roots[i-1],w);
    // Descending stages produce bit-reversed frequencies. Ascending stages
    // consume that same order, so the product needs no permutation.
    auto transform = [&](auto& values, bool ascending) {
        for (size_t k = ascending ? 1 : n/2; k && k < n; k = ascending ? k*2 : k/2) {
            auto stride = n/(2*k);
            for (size_t i = 0; i < n; i += 2*k) for (size_t j = 0; j < k; ++j) {
                auto& u = values[i+j];
                auto& v = values[i+j+k];
                if (ascending) v = mul(v,roots[j*stride]);
                auto sum = u+v, diff = u+mod-v;
                u = sum < mod ? sum : sum-mod;
                v = diff < mod ? diff : diff-mod;
                if (!ascending) v = mul(v,roots[j*stride]);
            }
        }
    };
    for (auto* v : {&a,&b}) {
        for (auto& x : *v) x %= mod;
        v->resize(n);
        transform(*v,false);
    }
    for (size_t i = 0; i < n; ++i) a[i] = mul(a[i],b[i]);
    transform(a,true);
    std::reverse(a.begin()+1,a.end());
    a.resize(count);
    auto inverse = detail::ntt_power<mod>(n,mod-2);
    for (auto& x : a) x = mul(x,inverse);
    return a;
}
} // namespace cp
#endif

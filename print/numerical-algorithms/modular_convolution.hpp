// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_MODULAR_CONVOLUTION_HPP
#define CP_PRINT_MODULAR_CONVOLUTION_HPP
#include "../notation.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace cp {
using std::reverse;
using Coefficients = std::vector<std::uint32_t>;
using std::size_t;
using std::uint32_t;
using std::uint64_t;
using std::vector;

namespace detail {
constexpr uint32_t ntt_prime_a = 998244353;
constexpr size_t ntt_max_length = size_t{1} << 23;

} // namespace detail

inline Coefficients convolve_mod(Coefficients a,
    Coefficients b, uint32_t modulus = detail::ntt_prime_a) {
    constexpr auto mod = detail::ntt_prime_a;
    assert(modulus == mod);
    (void)modulus;
    if (a.empty() || b.empty()) return {};
    auto count = a.size()+b.size()-1;
    assert(count <= detail::ntt_max_length);
    auto mul = [](auto x, auto y) { return uint64_t(x)*y % mod; };
    auto n = detail::ntt_max_length;
    // 3^119 is a primitive root of order 2^23. Squaring halves the order.
    uint32_t w = 15311432;
    while (n/2 >= count) {
        n /= 2;
        w = mul(w,w);
    }
    Coefficients roots(n/2,1);
    for (size_t i = 1; i < roots.size(); ++i) roots[i] = mul(roots[i-1],w);
    Coefficients work(n);
    auto transform = [&](auto& values) {
        for (size_t k = 1; k < n; k *= 2) {
            auto stride = n/(2*k);
            CP_FOR(i,n/2) {
                auto j = i&(k-1), dest = 2*i-j;
                auto u = uint64_t(values[i]);
                auto v = mul(values[i+n/2],roots[j*stride]);
                work[dest] = (u+v)%mod;
                work[dest+k] = (u+mod-v)%mod;
            }
            values.swap(work);
        }
    };
    for (auto* v : {&a,&b}) {
        v->resize(n);
        transform(*v);
    }
    CP_FOR(i,n) a[i] = mul(a[i],b[i]);
    reverse(a.begin()+1,a.end());
    transform(a);
    a.resize(count);
    // n divides mod-1, so n*(mod-(mod-1)/n) is 1 modulo mod.
    auto inverse = mod-(mod-1)/n;
    for (auto& x : a) x = mul(x,inverse);
    return a;
}
} // namespace cp
#endif

// SPDX-License-Identifier: MIT
#ifndef CP_CONVOLUTION_998244353_HPP
#define CP_CONVOLUTION_998244353_HPP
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

inline Coefficients convolution_998244353(Coefficients a, Coefficients b) {
    constexpr uint32_t mod = 998244353;
    if (a.empty() || b.empty()) return {};
    auto count = a.size()+b.size()-1;
    size_t n = 1 << 23;
    assert(count <= n);
    auto mul = [](auto x, auto y) { return uint64_t(x)*y % mod; };
    // 3^119 is a primitive root of order 2^23. Squaring halves the order.
    uint32_t w = 15311432;
    while (n/2 >= count) {
        n /= 2;
        w = mul(w,w);
    }
    auto half = n/2;
    Coefficients roots(half,1);
    for (size_t i = 1; i < half; ++i) roots[i] = mul(roots[i-1],w);
    Coefficients work(n);
    auto transform = [&](auto& values) {
        for (size_t k = 1; k < n; k *= 2) {
            auto stride = half/k;
            for (size_t i = 0; i < half; ++i) {
                auto j = i&(k-1), dest = 2*i-j;
                auto u = uint64_t(values[i]);
                auto v = mul(values[i+half],roots[j*stride]);
                work[dest] = (u+v)%mod;
                work[dest+k] = (u+mod-v)%mod;
            }
            values.swap(work);
        }
    };
    a.resize(n);
    b.resize(n);
    transform(a);
    transform(b);
    for (size_t i = 0; i < n; ++i) a[i] = mul(a[i],b[i]);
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
